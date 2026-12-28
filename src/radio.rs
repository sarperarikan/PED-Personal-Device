//! Bounded remote registry and HID encoding. SDK calls are isolated below.
use core::{fmt::Write, str};
const INVALID: i32 = -1;
const SHORT: i32 = -2;
const IO: i32 = -3;
const ABSENT: i32 = -4;
const FULL: i32 = -5;
const MAX_KEYS: u8 = 16;
const NAME: usize = 40;
const RECORD: usize = NAME + 4;

#[derive(Clone, Copy)]
struct Remote([u8; RECORD]);
impl Remote {
    fn new(spec: &str) -> Option<Self> {
        let mut fields = spec.split('\t');
        let name = fields.next()?;
        let addr = fields.next()?;
        let cmd = fields.next()?;
        if fields.next().is_some()
            || !valid_name(name)
            || ![addr, cmd]
                .iter()
                .all(|s| s.bytes().all(|c| c.is_ascii_digit()))
        {
            return None;
        }
        let mut r = Self([0; RECORD]);
        r.0[0] = name.len() as u8;
        r.0[1..3].copy_from_slice(&addr.parse::<u16>().ok()?.to_le_bytes());
        r.0[3] = cmd.parse().ok()?;
        r.0[4..4 + name.len()].copy_from_slice(name.as_bytes());
        Some(r)
    }
    fn name(&self) -> Result<&str, i32> {
        let bytes = self.0.get(4..4 + usize::from(self.0[0])).ok_or(IO)?;
        str::from_utf8(bytes)
            .ok()
            .filter(|s| valid_name(s))
            .ok_or(IO)
    }
    fn addr(&self) -> u16 {
        u16::from_le_bytes([self.0[1], self.0[2]])
    }
    // NEC is LSB-first. Use the extended form only for two-byte addresses.
    fn frame(&self) -> u32 {
        let lo = self.0[1];
        let hi = if self.0[2] == 0 { !lo } else { self.0[2] };
        let cmd = self.0[3];
        u32::from_le_bytes([lo, hi, cmd, !cmd])
    }
}
fn valid_name(s: &str) -> bool {
    !s.is_empty()
        && s.len() <= NAME
        && s.trim() == s
        && !s.chars().any(|c| {
            c.is_control() || matches!(c,'"'|'\\'|'\u{202a}'..='\u{202e}'|'\u{2066}'..='\u{2069}')
        })
}
struct Writer<'a>(&'a mut [u8], usize);
impl core::fmt::Write for Writer<'_> {
    fn write_str(&mut self, s: &str) -> core::fmt::Result {
        let end = self.1 + s.len();
        self.0
            .get_mut(self.1..end)
            .ok_or(core::fmt::Error)?
            .copy_from_slice(s.as_bytes());
        self.1 = end;
        Ok(())
    }
}
trait Registry {
    fn read(&self, slot: u8) -> Result<Option<Remote>, i32>;
    fn update(&mut self, slot: u8, value: Option<&Remote>) -> Result<(), i32>;
    fn send(&mut self, frame: u32) -> Result<(), i32>;
}
fn remotes(hw: &mut impl Registry, action: u32, input: &[u8], out: &mut [u8]) -> Result<i32, i32> {
    let arg = str::from_utf8(input).map_err(|_| INVALID)?;
    let new = if action == 1 {
        Some(Remote::new(arg).ok_or(INVALID)?)
    } else {
        None
    };
    let target = match &new {
        Some(v) => v.name()?,
        None => arg,
    };
    if action != 0 && !valid_name(target) {
        return Err(INVALID);
    }
    let mut free = None;
    let mut w = Writer(out, 0);
    if action == 0 {
        w.write_char('[').map_err(|_| SHORT)?;
    }
    for slot in 0..MAX_KEYS {
        if let Some(key) = hw.read(slot)? {
            let name = key.name()?;
            if action == 0 {
                if w.1 > 1 {
                    w.write_char(',').map_err(|_| SHORT)?;
                }
                write!(
                    w,
                    "{{\"name\":\"{}\",\"address\":{},\"command\":{}}}",
                    name,
                    key.addr(),
                    key.0[3]
                )
                .map_err(|_| SHORT)?;
            } else if name == target {
                match action {
                    1 | 3 => hw.update(slot, new.as_ref())?,
                    2 => hw.send(key.frame())?,
                    _ => return Err(INVALID),
                }
                return Ok(0);
            }
        } else if free.is_none() {
            free = Some(slot);
        }
    }
    if action == 0 {
        w.write_char(']').map_err(|_| SHORT)?;
        return Ok(w.1 as i32);
    }
    if let Some(key) = new {
        hw.update(free.ok_or(FULL)?, Some(&key))?;
        return Ok(0);
    }
    Err(ABSENT)
}

// Physical US-layout usages. The connected host selects its keyboard locale.
fn hid(input: &[u8]) -> Option<[u8; 8]> {
    let mut flags = input.get(1).copied().unwrap_or(0);
    let c = *input.first()?;
    let code = if let [0, _, raw @ 4..=0x73] = input {
        *raw
    } else {
        if input.len() > 2 {
            return None;
        }
        match c {
            b'a'..=b'z' => 4 + c - b'a',
            b'A'..=b'Z' => {
                flags |= 2;
                4 + c - b'A'
            }
            b'\n' | b'\r' => 40,
            27 => 41,
            8 | 127 => 42,
            b'\t' => 43,
            b' ' => 44,
            _ => {
                const PLAIN: &[u8] = b"1234567890-=[]\\;'\x60,./";
                const UPPER: &[u8] = b"!@#$%^&*()_+{}|:\"~<>?";
                const USAGE: [u8; 21] = [
                    30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 45, 46, 47, 48, 49, 51, 52, 53, 54, 55,
                    56,
                ];
                let pos = PLAIN.iter().position(|x| *x == c).or_else(|| {
                    flags |= 2;
                    UPPER.iter().position(|x| *x == c)
                })?;
                USAGE[pos]
            }
        }
    };
    Some([flags, 0, code, 0, 0, 0, 0, 0])
}
// Input is an unshifted physical keyboard usage, modifier mask, Fn, and
// Turkish shortcut flag. The host interprets the report using its own layout.
fn physical_hid(input: &[u8]) -> Option<[u8; 8]> {
    let &[usage @ 4..=56, mods @ 0..=15, function @ 0..=1, turkish @ 0..=1] = input else {
        return None;
    };
    const SHIFT: u8 = 2;
    let shifted = mods & SHIFT != 0;
    let alternate = match usage {
        12 => 52, // dotless i -> dotted i
        24 => 48, // u -> ü
        18 => 54, // o -> ö
        10 => 47, // g -> ğ
        22 => 51, // s -> ş
        6 => 55,  // c -> ç
        _ => 0,
    };
    let (key, flags) = if turkish == 1 && alternate != 0 && mods & !SHIFT == 0 {
        (
            if shifted { alternate } else { usage },
            if function == 1 { SHIFT } else { 0 },
        )
    } else if function == 1 {
        // Preserve the Cardputer's navigation layer.
        (
            match usage {
                51 => 82,
                55 => 81,
                54 => 80,
                56 => 79,
                _ => 41,
            },
            mods,
        )
    } else {
        (usage, mods)
    };
    hid(&[0, flags, key])
}

fn valid_pass(pass: &[u8]) -> bool {
    (12..=63).contains(&pass.len())
        && pass.iter().all(|b| matches!(b, 33..=126))
        && pass.windows(2).any(|p| p[0] != p[1])
}

#[cfg(target_arch = "xtensa")]
mod esp {
    use super::*;
    extern "C" {
        fn ami_ir_read(slot: u8, dst: *mut u8) -> i32;
        fn ami_ir_set(slot: u8, src: *const u8) -> i32;
        fn ami_ir_tx(frame: u32) -> i32;
        fn ami_hid_init() -> i32;
        fn ami_hid_status() -> i32;
        fn ami_hid_tap(report: *const u8) -> i32;
        fn ami_router(pass: *const u8, len: usize) -> i32;
    }
    struct Hardware;
    fn ok(rc: i32) -> Result<(), i32> {
        if rc < 0 {
            Err(rc)
        } else {
            Ok(())
        }
    }
    impl Registry for Hardware {
        fn read(&self, slot: u8) -> Result<Option<Remote>, i32> {
            let mut key = Remote([0; RECORD]);
            match unsafe { ami_ir_read(slot, key.0.as_mut_ptr()) } {
                0 => Ok(None),
                1 => Ok(Some(key)),
                _ => Err(IO),
            }
        }
        fn update(&mut self, slot: u8, value: Option<&Remote>) -> Result<(), i32> {
            let p = value.map_or(core::ptr::null(), |key| key.0.as_ptr());
            ok(unsafe { ami_ir_set(slot, p) })
        }
        fn send(&mut self, frame: u32) -> Result<(), i32> {
            ok(unsafe { ami_ir_tx(frame) })
        }
    }
    pub(super) fn run(action: u32, input: &[u8], out: &mut [u8]) -> i32 {
        match action {
            0..=3 => remotes(&mut Hardware, action, input, out).unwrap_or_else(|e| e),
            4 | 8 => {
                if out.len() < 9 {
                    return SHORT;
                }
                let result = unsafe {
                    if action == 4 {
                        ami_hid_init()
                    } else {
                        ami_hid_status()
                    }
                };
                if result < 0 {
                    return result;
                }
                let mut w = Writer(out, 0);
                let written = if result == 1_000_000 {
                    w.write_str("connected")
                } else {
                    write!(w, "{:06}", result)
                };
                if written.is_err() {
                    SHORT
                } else {
                    w.1 as i32
                }
            }
            5 | 9 => match if action == 9 {
                physical_hid(input)
            } else {
                hid(input)
            } {
                Some(report) => unsafe { ami_hid_tap(report.as_ptr()) },
                None => INVALID,
            },
            6 if valid_pass(input) => unsafe { ami_router(input.as_ptr(), input.len()) },
            7 => unsafe { ami_router(core::ptr::null(), 0) },
            _ => INVALID,
        }
    }
}

/// Return number of output bytes without NUL, or a negative status.
/// # Safety
/// Called by one dispatcher. Buffers must be disjoint and valid for the
/// supplied lengths. Operations 4, 5, 8, 9 are reserved to the physical device.
#[cfg(target_arch = "xtensa")]
#[no_mangle]
pub unsafe extern "C" fn os_radio(
    action: u32,
    input: *const u8,
    len: usize,
    out: *mut u8,
    cap: usize,
) -> i32 {
    if len > 128 || cap > 65536 || (len != 0 && input.is_null()) || (cap != 0 && out.is_null()) {
        return INVALID;
    }
    let src = if len == 0 {
        &[]
    } else {
        unsafe { core::slice::from_raw_parts(input, len) }
    };
    let dst = if cap == 0 {
        &mut []
    } else {
        unsafe { core::slice::from_raw_parts_mut(out, cap) }
    };
    esp::run(action, src, dst)
}

#[cfg(test)]
mod tests {
    use super::*;
    #[derive(Default)]
    struct Mock {
        slots: [Option<Remote>; MAX_KEYS as usize],
        last: Option<u32>,
    }
    impl Registry for Mock {
        fn read(&self, k: u8) -> Result<Option<Remote>, i32> {
            Ok(self.slots[k as usize])
        }
        fn update(&mut self, k: u8, v: Option<&Remote>) -> Result<(), i32> {
            self.slots[k as usize] = v.copied();
            Ok(())
        }
        fn send(&mut self, frame: u32) -> Result<(), i32> {
            self.last = Some(frame);
            Ok(())
        }
    }
    #[test]
    fn full_ascii_and_shortcuts() {
        for x in 32..=126 {
            assert!(hid(&[x]).is_some());
        }
        assert_eq!(hid(&[b'C', 1]).unwrap(), [3, 0, 6, 0, 0, 0, 0, 0]);
        assert_eq!(hid(&[0, 8, 0x4f]).unwrap(), [8, 0, 0x4f, 0, 0, 0, 0, 0]);
        assert_eq!(hid(b"?").unwrap()[2], 56);
        for bad in [&[][..], &[0], &[0, 0, 1], &[0, 0, 0xff], &[b'A', 1, 5]] {
            assert!(hid(bad).is_none());
        }
    }
    #[test]
    fn turkish_q_letter_layer() {
        for (base, accent) in [(12, 52), (24, 48), (18, 54), (10, 47), (22, 51), (6, 55)] {
            for (shift, function, out_mod, out_key) in [
                (0, 0, 0, base),
                (2, 0, 0, accent),
                (0, 1, 2, base),
                (2, 1, 2, accent),
            ] {
                assert_eq!(
                    physical_hid(&[base, shift, function, 1]),
                    Some([out_mod, 0, out_key, 0, 0, 0, 0, 0])
                );
            }
            for mods in 0..16 {
                assert_eq!(
                    physical_hid(&[base, mods, 0, 0]),
                    Some([mods, 0, base, 0, 0, 0, 0, 0])
                );
                if mods & !2 != 0 {
                    assert_eq!(
                        physical_hid(&[base, mods, 0, 1]),
                        Some([mods, 0, base, 0, 0, 0, 0, 0])
                    )
                }
            }
        }
    }
    #[test]
    fn preserve_navigation_and_function_keys() {
        for (raw, key) in [(51, 82), (55, 81), (54, 80), (56, 79), (44, 41)] {
            assert_eq!(physical_hid(&[raw, 2, 1, 1]).unwrap()[2], key);
        }
        assert_eq!(
            physical_hid(&[4, 2, 0, 1]).unwrap(),
            [2, 0, 4, 0, 0, 0, 0, 0]
        );
        for bad in [
            [3, 0, 0, 0],
            [57, 0, 0, 0],
            [12, 16, 0, 1],
            [12, 0, 2, 1],
            [12, 0, 0, 2],
        ] {
            assert!(physical_hid(&bad).is_none())
        }
    }
    #[test]
    fn records() {
        let mut hw = Mock::default();
        let mut b = [0; 2048];
        assert_eq!(remotes(&mut hw, 0, b"", &mut b), Ok(2));
        assert_eq!(remotes(&mut hw, 1, "Aç\t2\t3".as_bytes(), &mut b), Ok(0));
        assert_eq!(remotes(&mut hw, 2, "Aç".as_bytes(), &mut b), Ok(0));
        assert_eq!(hw.last, Some(0xfc03fd02));
        remotes(&mut hw, 1, "Aç\t4660\t255".as_bytes(), &mut b).unwrap();
        remotes(&mut hw, 2, "Aç".as_bytes(), &mut b).unwrap();
        assert_eq!(hw.last, Some(0x00ff1234));
        let n = remotes(&mut hw, 0, b"", &mut b).unwrap();
        assert_eq!(
            str::from_utf8(&b[..n as usize]).unwrap(),
            r#"[{"name":"Aç","address":4660,"command":255}]"#
        );
        assert_eq!(remotes(&mut hw, 0, b"", &mut b[..10]), Err(SHORT));
        remotes(&mut hw, 3, "Aç".as_bytes(), &mut b).unwrap();
        assert_eq!(remotes(&mut hw, 2, "Aç".as_bytes(), &mut b), Err(ABSENT));
        for i in 0..MAX_KEYS {
            remotes(&mut hw, 1, format!("key{i}\t1\t2").as_bytes(), &mut b).unwrap();
        }
        assert_eq!(remotes(&mut hw, 1, b"extra\t2\t3", &mut b), Err(FULL));
    }
    #[test]
    fn reject_invalid() {
        for bad in [
            "A\t65536\t0",
            "a\t2\t256",
            "a\t0\t0\t0",
            "\t0\t0",
            "x\\x\t5\t3",
            "\"\t0\t0",
            "a\t-4\t0",
            "b\t+4\t0",
        ] {
            assert!(Remote::new(bad).is_none());
        }
        assert!(Remote([255; RECORD]).name().is_err());
        for bad in [&b"123"[..], &[0; 24], &[b'a'; 25]] {
            assert!(!valid_pass(bad));
        }
        assert!(valid_pass(b"sample-strong-5"));
    }
}
