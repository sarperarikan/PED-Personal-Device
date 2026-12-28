#[test]
fn all_keys() {
    for key in 1..=265 {
        let mut pair = Pair::default();
        assert!(!pair.accept(key, 100, true));
        assert!(pair.accept(key, 3100, true));
        assert!(!pair.accept(key, 3101, true));
        assert!(!pair.accept(key, 6102, true));
        assert!(!pair.accept(key + 1, 6103, true));
        assert!(!pair.accept(key, 6104, true));
        assert!(pair.accept(key, 6105, false));
        assert!(!pair.accept(key, 6106, true));
    }
}
#[test]
fn timer_wrap() {
    let mut p = Pair::default();
    assert!(!p.accept(13, u32::MAX - 200, true));
    assert!(p.accept(13, 100, true));
}
#[repr(C)]
#[derive(Default)]
pub struct Pair {
    key: u32,
    at: u32,
}
impl Pair {
    fn accept(&mut self, key: u32, now: u32, enabled: bool) -> bool {
        if !enabled || (key != 0 && self.key == key && now.wrapping_sub(self.at) <= 3000) {
            self.key = 0;
            return true;
        }
        self.key = key;
        self.at = now;
        false
    }
}
/// # Safety
/// A single device input task owns the pair for the lifetime of this call.
#[no_mangle]
pub unsafe extern "C" fn os_accept(pair: *mut Pair, key: u32, now: u32, enabled: u32) -> i32 {
    pair.as_mut()
        .is_some_and(|p| p.accept(key, now, enabled != 0)) as i32
}

#[repr(C)]
#[derive(Default)]
pub struct CtrlExit {
    first: u32,
    count: u32,
    down: u32,
}

#[no_mangle]
pub extern "C" fn os_ctrl_exit(state: &mut CtrlExit, ctrl: u32, other: u32, now: u32) -> i32 {
    // A chord invalidates even a Ctrl that remains down after its partner is released.
    if other != 0 {
        state.count = 0;
        state.down = ctrl;
        return 0;
    }
    if ctrl != 0 {
        if state.down == 0 {
            if state.count == 0 || now.wrapping_sub(state.first) > 3000 {
                state.first = now;
                state.count = 0;
            }
            state.count += 1;
            state.down = 1;
        }
        return 0;
    }
    if state.down == 0 {
        return 0;
    }
    state.down = 0;
    if now.wrapping_sub(state.first) > 3000 {
        state.count = 0;
    }
    if state.count == 3 {
        state.count = 0;
        return 1;
    }
    0
}

#[test]
fn three_ctrl_releases_exit_keyboard() {
    let mut s = CtrlExit::default();
    for i in 0..3 {
        assert_eq!(os_ctrl_exit(&mut s, 1, 0, i * 500), 0);
        assert_eq!(os_ctrl_exit(&mut s, 0, 0, i * 500 + 80), (i == 2) as i32);
    }
}

#[test]
fn holding_ctrl_or_using_a_shortcut_does_not_exit() {
    let mut s = CtrlExit::default();
    for t in 0..50 {
        assert_eq!(os_ctrl_exit(&mut s, 1, 0, t), 0);
    }
    for (c, other) in [
        (0, 0),
        (1, 0),
        (0, 0),
        (1, 0),
        (1, 1),
        (1, 0),
        (0, 0),
        (1, 0),
        (0, 0),
        (1, 0),
        (0, 0),
        (0, 1),
        (1, 0),
        (0, 0),
    ] {
        assert_eq!(os_ctrl_exit(&mut s, c, other, 100), 0);
    }
}

#[test]
fn ctrl_exit_deadline_includes_release_and_handles_clock_wrap() {
    for elapsed in [3000, 3001] {
        let mut s = CtrlExit::default();
        let start = u32::MAX - 1500;
        for t in [0, 1200, 2800] {
            assert_eq!(os_ctrl_exit(&mut s, 1, 0, start.wrapping_add(t)), 0);
            let end = if t == 2800 { elapsed } else { t + 50 };
            assert_eq!(
                os_ctrl_exit(&mut s, 0, 0, start.wrapping_add(end)),
                (end == 3000) as i32
            );
        }
    }
}
