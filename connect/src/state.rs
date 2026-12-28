//! Connect v1 state. A single cross-process lock covers read/modify/replace.
//! A failed disk write consumes neither the code nor a device slot.
use rand::{rngs::OsRng, Rng, RngCore};
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use std::{
    fs::{self, File},
    io::{self, Write},
    path::{Path, PathBuf},
    time::{SystemTime, UNIX_EPOCH},
};
use subtle::ConstantTimeEq;
use tempfile::NamedTempFile;

pub const TTL: u64 = 300;
const MAX_FAILURES: u8 = 3;
const MAX_DEVICES: usize = 64;

pub fn digest(b: &[u8]) -> String {
    format!("{:X}", Sha256::digest(b))
}
pub fn now() -> u64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .unwrap_or_default()
        .as_secs()
}
fn random() -> String {
    let mut b = [0u8; 32];
    OsRng.fill_bytes(&mut b);
    b.iter().map(|n| format!("{n:02x}")).collect()
}
fn equal(a: &str, b: &str) -> bool {
    a.as_bytes().ct_eq(b.as_bytes()).into()
}

#[derive(Serialize, Deserialize)]
struct Device {
    id: String,
    created: u64,
    hash: String,
}
#[derive(Serialize, Deserialize)]
struct Ticket {
    start: u64,
    failures: u8,
    hash: String,
    salt: String,
}
#[derive(Serialize, Deserialize)]
pub struct Database {
    version: u8,
    pub provider: String,
    pub fingerprint: String,
    #[serde(default)]
    pub url: String,
    ticket: Option<Ticket>,
    devices: Vec<Device>,
}
impl Database {
    pub fn issue(&mut self, at: u64) -> io::Result<String> {
        if self.devices.len() >= MAX_DEVICES {
            return Err(io::Error::other(
                "Cihaz sınırı doldu. Önce eski bir cihazın yetkisini kaldırın.",
            ));
        }
        let code = format!("{:04}", OsRng.gen_range(0..10_000u32));
        let salt = random();
        self.ticket = Some(Ticket {
            start: at,
            failures: 0,
            hash: digest(format!("{salt}:{code}").as_bytes()),
            salt,
        });
        Ok(code)
    }
    pub fn redeem(&mut self, at: u64, provider: &str, code: &str) -> Option<String> {
        let t = self.ticket.as_mut()?;
        if at < t.start || at - t.start >= TTL || self.devices.len() >= MAX_DEVICES {
            self.ticket = None;
            return None;
        }
        if provider != self.provider
            || code.len() != 4
            || !code.bytes().all(|c| c.is_ascii_digit())
            || !equal(&t.hash, &digest(format!("{}:{code}", t.salt).as_bytes()))
        {
            t.failures += 1;
            if t.failures >= MAX_FAILURES {
                self.ticket = None
            }
            return None;
        }
        self.ticket = None;
        let secret = random();
        self.devices.push(Device {
            id: random()[..16].to_string(),
            created: at,
            hash: digest(secret.as_bytes()),
        });
        Some(secret)
    }
    pub fn valid(&self, token: &str) -> bool {
        if token.len() != 64 {
            return false;
        }
        let hash = digest(token.as_bytes());
        self.devices.iter().any(|d| equal(&d.hash, &hash))
    }
    pub fn list(&self) {
        for d in &self.devices {
            println!("{}  {}  {}", d.id, self.provider, d.created)
        }
    }
    pub fn revoke(&mut self, id: &str) -> bool {
        let n = self.devices.len();
        self.devices.retain(|d| d.id != id);
        n != self.devices.len()
    }
}

pub fn write_atomic(path: &Path, bytes: &[u8]) -> io::Result<()> {
    let mut tmp = NamedTempFile::new_in(path.parent().unwrap())?;
    tmp.write_all(bytes)?;
    tmp.as_file().sync_all()?;
    tmp.persist(path).map_err(|e| e.error)?;
    Ok(())
}
#[derive(Clone)]
pub struct Store(pub PathBuf);
impl Store {
    pub fn open(path: PathBuf) -> io::Result<Self> {
        if !path.exists() {
            let mut dir = fs::DirBuilder::new();
            #[cfg(unix)]
            {
                use std::os::unix::fs::DirBuilderExt;
                dir.mode(0o700);
            }
            dir.recursive(true).create(&path)?;
        }
        let meta = fs::symlink_metadata(&path)?;
        if !meta.is_dir() {
            return Err(io::Error::other("Profil dizini gerekli."));
        }
        #[cfg(unix)]
        {
            use std::os::unix::fs::PermissionsExt;
            if meta.permissions().mode() & 0o077 != 0 {
                return Err(io::Error::other(
                    "Profil dizini yalnızca kullanıcıya açık olmalı (0700).",
                ));
            }
        }
        Ok(Self(path))
    }
    pub fn lock(&self, name: &str) -> io::Result<File> {
        File::options()
            .read(true)
            .write(true)
            .create(true)
            .truncate(false)
            .open(self.0.join(name))
    }
    fn load(&self) -> io::Result<Database> {
        let db: Database = serde_json::from_slice(&fs::read(self.0.join("devices.json"))?)?;
        if db.version != 1 {
            return Err(io::Error::other("Desteklenmeyen profil sürümü."));
        }
        Ok(db)
    }
    fn save(&self, db: &Database) -> io::Result<()> {
        write_atomic(&self.0.join("devices.json"), &serde_json::to_vec(db)?)
    }
    pub fn start(&self, provider: &str, fingerprint: &str, url: &str) -> io::Result<()> {
        let lock = self.lock("state.lock")?;
        lock.lock()?;
        let mut db = match self.load() {
            Ok(db) => db,
            Err(e) if e.kind() == io::ErrorKind::NotFound => Database {
                version: 1,
                provider: provider.to_owned(),
                fingerprint: String::new(),
                url: String::new(),
                ticket: None,
                devices: Vec::new(),
            },
            Err(e) => return Err(e),
        };
        if db.provider != provider {
            return Err(io::Error::other(
                "Başka sağlayıcı için farklı bir AMI_CONNECT_HOME kullanın.",
            ));
        }
        db.url = url.to_owned();
        db.fingerprint = fingerprint.to_owned();
        db.ticket = None;
        self.save(&db)
    }
    pub fn read(&self) -> io::Result<Database> {
        let lock = self.lock("state.lock")?;
        lock.lock_shared()?;
        self.load()
    }
    pub fn change<R>(&self, f: impl FnOnce(&mut Database) -> R) -> io::Result<R> {
        let lock = self.lock("state.lock")?;
        lock.lock()?;
        let mut db = self.load()?;
        let result = f(&mut db);
        self.save(&db)?;
        Ok(result)
    }
    pub fn exchange(&self, at: u64, provider: &str, code: &str) -> io::Result<Option<String>> {
        let lock = self.lock("state.lock")?;
        lock.lock()?;
        let mut db = self.load()?;
        if db.ticket.is_none() {
            return Ok(None);
        }
        let answer = db.redeem(at, provider, code);
        self.save(&db)?;
        Ok(answer)
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    fn fresh() -> (tempfile::TempDir, Store) {
        let dir = tempfile::tempdir().unwrap();
        let store = Store::open(dir.path().join("test")).unwrap();
        store.start("hermes", "A", "url").unwrap();
        (dir, store)
    }
    #[test]
    fn race_and_revoke() {
        let (_dir, s) = fresh();
        let pin = s.change(|db| db.issue(100)).unwrap().unwrap();
        let jobs: Vec<_> = (0..8)
            .map(|_| {
                let st = s.clone();
                let p = pin.clone();
                std::thread::spawn(move || st.exchange(101, "hermes", &p).unwrap())
            })
            .collect();
        let ok: Vec<_> = jobs.into_iter().filter_map(|j| j.join().unwrap()).collect();
        assert_eq!(ok.len(), 1);
        assert!(s.read().unwrap().valid(&ok[0]));
        assert!(
            !String::from_utf8(fs::read(s.0.join("devices.json")).unwrap())
                .unwrap()
                .contains(&ok[0])
        );
        let id = s.read().unwrap().devices[0].id.clone();
        s.start("hermes", "B", "url").unwrap();
        assert!(s.read().unwrap().valid(&ok[0]));
        assert!(s.change(|db| db.revoke(&id)).unwrap());
        assert!(!s.read().unwrap().valid(&ok[0]))
    }
    #[test]
    fn expiration_lockout_and_restart() {
        let (_dir, s) = fresh();
        assert!(s.start("openclaw", "B", "url").is_err());
        for failures in [2, 3] {
            let pin = s.change(|db| db.issue(100)).unwrap().unwrap();
            assert_eq!(pin.len(),4);
            assert!(pin.bytes().all(|b| b.is_ascii_digit()));
            for _ in 0..failures {
                assert!(s.exchange(101, "hermes", "invalid").unwrap().is_none())
            }
            assert_eq!(
                s.exchange(399, "hermes", &pin).unwrap().is_some(),
                failures == 2
            );
        }
        let pin = s.change(|db| db.issue(100)).unwrap().unwrap();
        assert!(s.exchange(400, "hermes", &pin).unwrap().is_none());
        let pin = s.change(|db| db.issue(100)).unwrap().unwrap();
        assert!(s.exchange(101, "openclaw", &pin).unwrap().is_none());
        s.start("hermes", "C", "url").unwrap();
        assert!(s.exchange(101, "hermes", &pin).unwrap().is_none())
    }
}
