//! AccessiMind Connect v1. HTTPS only. Yalnızca HTTPS.
//! POST /ami/connect {provider,code} -> {provider,token}. No retries. Yeniden göndermeyin.
//! POST /ami/test (Bearer) checks local configuration. Yerel yapılandırmayı doğrular.
//! POST /ami/voice (Bearer) PCM16 LE mono 16 kHz. Monitor 429/502/503 without payloads.
//! Gövde kaydetmeden 429/502/503 oranlarını izleyin. Bağlantı kaybında list/revoke ile
//! yarım kalan kaydı kaldırıp tekrar eşleştirin. Revoke orphan IDs before pairing again.
//! Start server first. Back up identity.pem + devices.json together before upgrading.
//! Önce sunucuyu başlatın. Güncellemeden önce iki dosyayı birlikte yedekleyin.
//! Rollback may restore revoked tokens. Geri yükleme sonrası iptal edilen kayıtları kontrol edin.
mod state;
mod voice;

use axum::{
    body::to_bytes,
    extract::{Request, State},
    http::{header, StatusCode},
    response::{IntoResponse, Response},
    routing::post,
    Router,
};
use clap::{Parser, Subcommand, ValueEnum};
use hyper_util::{
    rt::{TokioIo, TokioTimer},
    service::TowerToHyperService,
};
use mdns_sd::{ServiceDaemon, ServiceInfo};
use serde::Deserialize;
use serde_json::json;
use state::{digest, now, write_atomic, Store, TTL};
use std::{
    env, fs,
    io::{self, BufReader},
    net::{IpAddr, Ipv4Addr, SocketAddr, UdpSocket},
    path::{Path, PathBuf},
    sync::Arc,
    time::Duration,
};
use tokio::{net::TcpListener, sync::Semaphore, time::timeout};
use tokio_rustls::{rustls::ServerConfig, TlsAcceptor};

type Result<T> = std::result::Result<T, Box<dyn std::error::Error + Send + Sync>>;
const SERVICE: &str = "_amiconnect._tcp.local.";
#[derive(Clone, Copy, ValueEnum)]
enum Provider {
    Openclaw,
    Hermes,
}
impl Provider {
    fn name(self) -> &'static str {
        match self {
            Self::Openclaw => "openclaw",
            Self::Hermes => "hermes",
        }
    }
}
#[derive(Parser)]
#[command(
    version,
    about = "AccessiMind Connect — HTTPS voice bridge / HTTPS ses geçidi"
)]
struct Cli {
    #[command(subcommand)]
    cmd: Command,
}
#[derive(Subcommand)]
enum Command {
    /// Start bridge / Ses geçidini başlat.
    Serve {
        #[arg(long, value_enum)]
        provider: Provider,
        #[arg(long, default_value = "0.0.0.0:18799")]
        bind: SocketAddr,
        #[arg(long)]
        advertise: Option<Ipv4Addr>,
        #[arg(long)]
        no_mdns: bool,
        #[arg(long)]
        public_url: Option<String>,
        #[arg(long, requires = "key")]
        cert: Option<PathBuf>,
        #[arg(long, requires = "cert")]
        key: Option<PathBuf>,
    },
    /// Generate a single-use pairing code / Tek kullanımlık eşleştirme kodu al.
    Pair {
        #[arg(long)]
        json: bool,
    },
    /// Device ID, provider, Unix time / Cihaz kimliği, sağlayıcı, Unix zamanı.
    List,
    /// Revoke one device / Cihaz yetkisini kaldır.
    Revoke { id: String },
}
fn home() -> Result<PathBuf> {
    if let Some(p) = env::var_os("AMI_CONNECT_HOME").filter(|p| !p.is_empty()) {
        return Ok(PathBuf::from(p));
    }
    let h = env::var_os(if cfg!(windows) { "USERPROFILE" } else { "HOME" })
        .ok_or("AMI_CONNECT_HOME gerekli.")?;
    Ok(PathBuf::from(h).join(".accessimind-connect"))
}

fn certificate(
    home: &Path,
    custom: Option<(&Path, &Path)>,
    ip: Ipv4Addr,
) -> Result<(TlsAcceptor, String)> {
    let (cert, key) = if let Some((cert, key)) = custom {
        (fs::read(cert)?, fs::read(key)?)
    } else {
        let path = home.join("identity.pem");
        if !path.try_exists()? {
            let pair = rcgen::generate_simple_self_signed(vec![
                ip.to_string(),
                "localhost".into(),
                "127.0.0.1".into(),
            ])?;
            write_atomic(
                &path,
                format!("{}{}", pair.cert.pem(), pair.key_pair.serialize_pem()).as_bytes(),
            )?;
        }
        let data = fs::read(path)?;
        (data.clone(), data)
    };
    let chain: Vec<_> =
        rustls_pemfile::certs(&mut BufReader::new(&cert[..])).collect::<io::Result<_>>()?;
    let fingerprint = digest(chain.first().ok_or("Eksik TLS sertifikası.")?.as_ref());
    let key =
        rustls_pemfile::private_key(&mut BufReader::new(&key[..]))?.ok_or("Eksik TLS anahtarı.")?;
    let config = ServerConfig::builder()
        .with_no_client_auth()
        .with_single_cert(chain, key)?;
    Ok((TlsAcceptor::from(Arc::new(config)), fingerprint))
}
fn default_address() -> io::Result<Ipv4Addr> {
    // Route lookup only. No packet is sent.
    let s = UdpSocket::bind("0.0.0.0:0")?;
    s.connect("192.0.2.1:9")?;
    match s.local_addr()?.ip() {
        IpAddr::V4(v) => Ok(v),
        _ => Err(io::Error::other("--advertise IPv4 gerekli.")),
    }
}
fn advertise(provider: &str, ip: Ipv4Addr, port: u16, id: &str) -> Result<ServiceDaemon> {
    if !ip.is_private() && !ip.is_link_local() {
        return Err("--advertise özel yerel IPv4 adresi bekliyor.".into());
    }
    let name = format!("AccessiMind-{provider}-{id}");
    let host = format!("ami-{}.local.", id.to_ascii_lowercase());
    let ad = ServiceInfo::new(
        SERVICE,
        &name,
        &host,
        IpAddr::V4(ip),
        port,
        &[("provider", provider), ("version", "1")][..],
    )?;
    let mdns = ServiceDaemon::new()?;
    mdns.register(ad)?;
    Ok(mdns)
}

#[derive(Clone)]
struct Bridge {
    store: Store,
    provider: &'static str,
    audio: Arc<Semaphore>,
}
#[derive(Deserialize)]
#[serde(deny_unknown_fields)]
struct Claim {
    code: String,
    provider: String,
}
type Reply = std::result::Result<Response, StatusCode>;
fn success(bytes: Vec<u8>, kind: &str) -> Response {
    let n = bytes.len();
    (
        [
            (header::CONTENT_TYPE, kind.to_owned()),
            (header::CONTENT_LENGTH, n.to_string()),
            (header::CACHE_CONTROL, "no-store".into()),
        ],
        bytes,
    )
        .into_response()
}
async fn read(req: Request, max: usize) -> std::result::Result<axum::body::Bytes, StatusCode> {
    timeout(Duration::from_secs(10), to_bytes(req.into_body(), max))
        .await
        .map_err(|_| StatusCode::REQUEST_TIMEOUT)?
        .map_err(|_| StatusCode::PAYLOAD_TOO_LARGE)
}
async fn pair(State(b): State<Bridge>, req: Request) -> Reply {
    if req.headers().contains_key(header::ORIGIN) {
        return Err(StatusCode::FORBIDDEN);
    }
    if !req
        .headers()
        .get(header::CONTENT_TYPE)
        .and_then(|h| h.to_str().ok())
        .is_some_and(|s| s.split(';').next() == Some("application/json"))
    {
        return Err(StatusCode::UNSUPPORTED_MEDIA_TYPE);
    }
    let c: Claim =
        serde_json::from_slice(&read(req, 1024).await?).map_err(|_| StatusCode::BAD_REQUEST)?;
    let token = tokio::task::spawn_blocking(move || b.store.exchange(now(), &c.provider, &c.code))
        .await
        .map_err(|_| StatusCode::INTERNAL_SERVER_ERROR)?
        .map_err(|_| StatusCode::SERVICE_UNAVAILABLE)?
        .ok_or(StatusCode::UNAUTHORIZED)?;
    Ok(success(
        json!({"provider":b.provider,"token":token})
            .to_string()
            .into_bytes(),
        "application/json",
    ))
}
async fn authorize(
    b: &Bridge,
    headers: &axum::http::HeaderMap,
) -> std::result::Result<(), StatusCode> {
    let token = headers
        .get(header::AUTHORIZATION)
        .and_then(|h| h.to_str().ok())
        .and_then(|s| s.strip_prefix("Bearer "))
        .ok_or(StatusCode::UNAUTHORIZED)?
        .to_owned();
    let s = b.store.clone();
    let valid = tokio::task::spawn_blocking(move || s.read().map(|db| db.valid(&token)))
        .await
        .map_err(|_| StatusCode::INTERNAL_SERVER_ERROR)?
        .map_err(|_| StatusCode::SERVICE_UNAVAILABLE)?;
    if !valid {
        return Err(StatusCode::UNAUTHORIZED);
    }
    Ok(())
}
async fn test(State(b): State<Bridge>, req: Request) -> Reply {
    authorize(&b, req.headers()).await?;
    voice::validate(b.provider).map_err(|_| StatusCode::SERVICE_UNAVAILABLE)?;
    Ok(success(
        json!({"ok":true,"provider":b.provider})
            .to_string()
            .into_bytes(),
        "application/json",
    ))
}
async fn audio(State(b): State<Bridge>, req: Request) -> Reply {
    let mode = match req.uri().path() {
        "/ami/voice-web" => voice::Mode::Turkish,
        "/ami/voice-web-en" => voice::Mode::English,
        "/ami/voice" => voice::Mode::Normal,
        _ => return Err(StatusCode::NOT_FOUND),
    };
    authorize(&b, req.headers()).await?;
    let permit = b
        .audio
        .try_acquire_owned()
        .map_err(|_| StatusCode::TOO_MANY_REQUESTS)?;
    let pcm = read(req, 256_000).await?;
    if pcm.is_empty() || pcm.len() % 2 != 0 {
        return Err(StatusCode::BAD_REQUEST);
    }
    let result = tokio::task::spawn_blocking(move || {
        let _permit = permit;
        voice::respond(b.provider, &pcm, mode)
    })
    .await
    .map_err(|_| StatusCode::INTERNAL_SERVER_ERROR)?;
    let bytes = result.map_err(|err| match err.as_str() {
        "no_voice" => StatusCode::UNPROCESSABLE_ENTITY,
        "web_unsupported" => StatusCode::NOT_IMPLEMENTED,
        "web_unverified" => StatusCode::FAILED_DEPENDENCY,
        _ => StatusCode::BAD_GATEWAY,
    })?;
    if bytes.is_empty() || bytes.len() % 2 != 0 || bytes.len() > 1_920_000 {
        return Err(StatusCode::BAD_GATEWAY);
    }
    Ok(success(bytes, "application/octet-stream"))
}
async fn serve(
    store: Store,
    provider: &'static str,
    bind: SocketAddr,
    ip: Ipv4Addr,
    no_mdns: bool,
    public_url: Option<String>,
    custom: Option<(&Path, &Path)>,
) -> Result<()> {
    let guard = store.lock("serve.lock")?;
    guard.try_lock().map_err(|_| "Profil zaten çalışıyor.")?;
    voice::validate(provider).map_err(|_| {
        "Ses bağlantısı yapılandırılamadı. Ses ve sağlayıcı ayarlarını kontrol edin."
    })?;
    let (tls, fp) = certificate(&store.0, custom, ip)?;
    let listener = TcpListener::bind(bind).await?;
    let port = listener.local_addr()?.port();
    let url = match public_url {
        Some(v) => {
            let u = reqwest::Url::parse(&v)?;
            if u.scheme() != "https"
                || !u.username().is_empty()
                || u.password().is_some()
                || u.query().is_some()
                || u.fragment().is_some()
                || !matches!(u.path(), "/" | "/ami" | "/ami/")
            {
                return Err("--public-url https://host[:port]/ami".into());
            }
            format!("{}/ami", u.origin().ascii_serialization())
        }
        None => format!("https://{ip}:{port}/ami"),
    };
    store.start(provider, &fp, &url)?;
    let _mdns = if no_mdns || bind.ip().is_loopback() {
        None
    } else {
        Some(advertise(provider, ip, port, &fp[..8])?)
    };
    let app = Router::new()
        .route("/ami/connect", post(pair))
        .route("/ami/test", post(test))
        .route("/ami/voice", post(audio))
        .route("/ami/voice-web", post(audio))
        .route("/ami/voice-web-en", post(audio))
        .with_state(Bridge {
            store,
            provider,
            audio: Arc::new(Semaphore::new(2)),
        });
    let clients = Arc::new(Semaphore::new(24));
    println!("AccessiMind Connect {provider} {bind}  SHA256 {fp}");
    loop {
        let (stream, _) = listener.accept().await?;
        let Ok(permit) = clients.clone().try_acquire_owned() else {
            continue;
        };
        let tls = tls.clone();
        let service = TowerToHyperService::new(app.clone());
        tokio::spawn(async move {
            let _slot = permit;
            let Ok(Ok(stream)) = timeout(Duration::from_secs(6), tls.accept(stream)).await else {
                return;
            };
            let mut http = hyper::server::conn::http1::Builder::new();
            http.keep_alive(false)
                .max_buf_size(16384)
                .timer(TokioTimer::new())
                .header_read_timeout(Duration::from_secs(8));
            let _ = timeout(
                Duration::from_secs(120),
                http.serve_connection(TokioIo::new(stream), service),
            )
            .await;
        });
    }
}

#[tokio::main(worker_threads = 2)]
async fn main() -> Result<()> {
    let args = Cli::parse();
    let s = Store::open(home()?)?;
    match args.cmd {
        Command::Serve {
            provider,
            bind,
            advertise,
            no_mdns,
            public_url,
            cert,
            key,
        } => {
            let ip = match (advertise, bind.ip()) {
                (Some(ip), _) => ip,
                (_, IpAddr::V4(v)) if !v.is_unspecified() => v,
                _ if no_mdns && public_url.is_some() => Ipv4Addr::LOCALHOST,
                _ => default_address()?,
            };
            serve(
                s,
                provider.name(),
                bind,
                ip,
                no_mdns,
                public_url,
                cert.as_deref().zip(key.as_deref()),
            )
            .await?
        }
        Command::Pair { json } => {
            let guard = s.lock("serve.lock")?;
            match guard.try_lock() {
                Ok(()) => return Err("Önce ami-connect serve başlatın.".into()),
                Err(std::fs::TryLockError::WouldBlock) => {}
                Err(e) => return Err(e.into()),
            }
            let (ticket, provider, fp, url) = s.change(|d| {
                (
                    d.issue(now()),
                    d.provider.clone(),
                    d.fingerprint.clone(),
                    d.url.clone(),
                )
            })?;
            let code = ticket?;
            if json {
                println!(
                    "{}",
                    json!({"code":code,"provider":provider,"fingerprint":fp,"expiresIn":TTL,"url":url})
                )
            } else {
                println!(
                    "{url}\n{}  Kod / Code  {}  (5 min)\nKimlik / ID  {}\nSHA256  {}",
                    provider,
                    code,
                    fp.get(..12).ok_or("Geçersiz sertifika kimliği.")?,
                    fp
                )
            }
        }
        Command::List => s.read()?.list(),
        Command::Revoke { id } => {
            if !s.change(|d| d.revoke(&id))? {
                return Err("Cihaz bulunamadı.".into());
            }
            println!("Yetki kaldırıldı / Revoked");
        }
    }
    Ok(())
}
