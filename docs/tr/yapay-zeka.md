# PED — Personal Device · Sesli asistanlar ve AccessiMind Connect

AccessiMind OS 0.6.0-dev · Genel paket · [English](../en/ai.md) · [Kurulum](kurulum.md) · [Kullanım](kullanim.md)

Önce [Wi-Fi ve panel kurulumunu](kurulum.md) tamamlayın. Genel paket hazır bir hesapla gelmez. Hangi sistemin sesinizi işlemesini istediğinize karar verin.

- **OpenAI API anahtarım var.** [Doğrudan OpenAI](#openai) ile başlayın. Kart internete bağlanır. Bilgisayarda bir hizmet açık tutmanız gerekmez.
- **OpenClaw veya Hermes kullanıyorum.** [Connect’i kurun](#connect), ardından [kartı eşleştirin](#pair). Asistan ve geçit açık kalmalı. Yerel ağda bile seçtiğiniz ses hizmeti internete ihtiyaç duyabilir.
- **Zaten uyumlu bir ses geçidim var.** [Connect’e bağlayın](#gateway) veya [elle tanımlayın](#manual).
- **Asistanım hazır.** [İlk sesli soruya](#talk) veya [sorun gidermeye](#help) geçin.

> **Gizlilik.** Kart bu sürümde ayarlarını şifrelenmemiş kalıcı bellekte saklar. Kartı ve anahtar dosyalarını koruyun. Paneli internete açmayın. İlk denemede kişisel bilgi içermeyen bir soru sorun. Asistanın kullanabileceği araç ve hesapları sınırlandırın. Sesli yanıtlar yapay zekâ ile üretilir.

## Bu kılavuzdaki tuşlar

**4 → 2**, ana menüde 4 ile Yapay zekâ bölümünü, ardından 2 ile OpenClaw’ı seçmek demektir. Çift basma açıksa her fiziksel tuşa üç saniye içinde iki kez basın. Bu kural Enter, üst düğme ve kodun her rakamı için de geçerlidir. Arka arkaya iki aynı rakam varsa toplam dört basış yapın. Tek basma modunda normal menüde rakamla seçin, Enter ile açın. Eşleştirme ekranında rakamları girip en sonda Enter ile onaylayın. Tarayıcıdaki düğmeleri bir kez etkinleştirin.

<a id="openai"></a>

## 1. Doğrudan OpenAI

1. Kartın HTTPS paneline girin. **Yapay zekâ** sayfasında **OpenAI** başlığını bulun. Ekran okuyucuyla başlıklar arasında gezinebilirsiniz.
2. **OpenAI API anahtarı** alanına hesabınıza ait API anahtarını girin. Panel `sk-` ile başlayan 10–256 karakterlik değerleri kabul eder. Kullanım ücret doğurabilir.
3. İsterseniz **Asistan talimatları** alanına “Türkçe, kısa ve doğrudan yanıt ver.” yazın. Sınır 512 bayttır. **Kalıcı notlar** için sınır 1024 bayttır. Türkçe harfler birden fazla bayt tutabilir. Sesiniz, talimatlarınız ve notlarınız OpenAI’a gönderilir. Gizli bilgi eklemeyin.
4. **OpenAI ayarlarını kaydet** düğmesini etkinleştirin. “Anahtar kayıtlı” ifadesi kartın veriyi sakladığını bildirir. Hesabın çalıştığını [sesli soruyla](#talk) sınayın.
5. Kartta **4 → 1** ile OpenAI’ı etkinleştirin. Panelden yapmak için **Sağlayıcı bağlantıları → Etkin sağlayıcı → OpenAI → Sağlayıcıları kaydet** yolunu izleyin. Kartta **1 → 3** ile etkin asistanı dinleyin.

Ayarları değiştirirken anahtar alanını boş bırakırsanız mevcut anahtar korunur. Yeni anahtar geçici geçmişi siler. **Geçici geçmiş** altında soruları, yanıtları ve varsa kaynak bağlantılarını inceleyin. **Geçici geçmişi temizle** veya **OpenAI anahtarını ve geçmişi kaldır** seçeneğini işaretleyip OpenAI ayarlarını kaydedin. Kalıcı not ve talimatları da kaldırmak istiyorsanız bunları ayrıca boşaltın. Karttan silmek hesabınızdaki anahtarı iptal etmez.

<a id="connect"></a>

## 2. OpenClaw veya Hermes için ses bağlantısını hazırlama

Connect, kartın ses kaydını alır ve yanıtı ses olarak geri gönderir. Asistanın çalıştığı bilgisayarda genel paketin **connect** klasörünü açın. Aşağıdaki iki yoldan birini seçin, ardından işletim sisteminize göre [hizmeti başlatın](#host). Kartın kendi paneli bu bilgisayarda çalışmaz.

### A. Sohbet API’si ve ayrı ses hizmeti

1. Asistanınızın sohbet API’sini etkinleştirip kendi ortamında çalıştığını doğrulayın. **OpenClaw** için ağ geçidinin `gateway.http.endpoints.chatCompletions.enabled` seçeneğini etkinleştirin. **Hermes** için `API_SERVER_ENABLED=true` ve güçlü bir `API_SERVER_KEY` yapılandırın. Ayarlardan sonra ilgili geçidi yeniden başlatın. Bu seçeneklerin kurulu asistan sürümünüzdeki karşılıklarını kontrol edin.
2. Asistan anahtarını ve farklı bir ses hizmeti anahtarını yalnızca hizmet kullanıcısının okuyabildiği iki ayrı dosyaya kaydedin. Her dosyada tek satır düz metin kullanın. Komutlara sadece dosyaların tam yollarını yazın. Bir değişken ile onun `_FILE` sürümünü aynı anda tanımlamayın. Bu seçenekte `AMI_VOICE_URL` tanımlı olmamalıdır.
3. Aşağıdaki tablodan asistanınıza ait değişkeni seçin. Connect ayarları asistanı çalıştıran makinedeki adreslere dayanır.

| Asistan | Anahtar dosyası değişkeni | Connect varsayılan adresi | Model |
| --- | --- | --- | --- |
| OpenClaw | `OPENCLAW_GATEWAY_TOKEN_FILE` | `http://127.0.0.1:18789/v1/chat/completions` | `openclaw` |
| Hermes | `API_SERVER_KEY_FILE` | `http://127.0.0.1:8642/v1/chat/completions` | `hermes-agent` |

**Ses hizmeti.** `AMI_SPEECH_KEY_FILE` ayrı ses hizmeti anahtarını gösterir. Varsayılan hizmet OpenAI’dır. Kayıt ve asistanın yanıt metni bu hizmete iletilir, ücret doğabilir. Sohbet API’sine her defasında tek kullanıcı mesajı gönderilir. Önceki sorunun hatırlanacağını varsaymayın. Gerektiğinde tam sohbet adresini `AMI_AGENT_URL`, modeli `AMI_AGENT_MODEL` ile ayarlayın.

Uyumlu bir ses hizmeti için `AMI_SPEECH_BASE` örneğin `http://127.0.0.1:8000/v1` olabilir. Hizmet, `/audio/transcriptions` yolunda WAV alıp JSON içinde `text`, `/audio/speech` yolunda JSON alıp 24 kHz tek kanallı PCM16 LE döndürmelidir. Model ve ses seçimi için `AMI_STT_MODEL`, `AMI_TTS_MODEL` ve `AMI_TTS_VOICE` kullanın. Sağlayıcınızda erişiminiz olan modelleri seçin.

<a id="gateway"></a>

### B. Mevcut bir ses geçidi

`AMI_VOICE_URL` değerini mevcut geçidin tam adresine ayarlayın, örneğin `http://127.0.0.1:9000/ami/voice`. `AMI_VOICE_TOKEN_FILE` geçidin Bearer anahtarı dosyasını, isteğe bağlı `AMI_VOICE_CA_FILE` özel sertifika otoritesinin PEM dosyasını gösterir. Bu ayarlar A seçeneğinin yerini alır. Connect’i kendisine yönlendirmeyin.

Geçit, `POST` ile `application/octet-stream` biçiminde ham 16 kHz, tek kanallı, işaretli 16 bit küçük uçlu PCM almalı ve HTTP 200 ile aynı biçimde yanıt vermelidir. Giriş en çok 8, yanıt en çok 60 saniyedir. Konuşma algılanmazsa HTTP 422 kullanılabilir. Connect, iki seçenekte de HTTP’yi yalnızca `127.0.0.1` ve `[::1]` için kabul eder. Diğer hedeflerde HTTPS kullanın. URL’ye kullanıcı adı, parola, sorgu veya bölüm işareti eklemeyin.

<a id="host"></a>

## 3. Connect’i başlatma

Yerel kurulum varsayılan olarak tüm IPv4 arayüzlerinde TCP 18799 dinler. Güvenlik duvarında erişimi güvendiğiniz yerel ağla sınırlandırın. Komutları paketin `connect` klasöründe çalıştırın. Örnek dosya adlarını kendi özel dosyalarınızla değiştirin. Tek bir sağlayıcı seçin.

### Windows · PowerShell

OpenClaw ve ayrı ses hizmeti için ilk PowerShell penceresinde çalıştırın.

```powershell
$env:OPENCLAW_GATEWAY_TOKEN_FILE = "$HOME\Secrets\openclaw.txt"
$env:AMI_SPEECH_KEY_FILE = "$HOME\Secrets\speech.txt"
.\ami-connect.exe serve --provider openclaw
```

Hermes kullanıyorsanız bunun yerine aşağıdaki komutları kullanın.

```powershell
$env:API_SERVER_KEY_FILE = "$HOME\Secrets\hermes.txt"
$env:AMI_SPEECH_KEY_FILE = "$HOME\Secrets\speech.txt"
.\ami-connect.exe serve --provider hermes
```

B seçeneğinde iki dosya değişkeni yerine `$env:AMI_VOICE_URL` ve `$env:AMI_VOICE_TOKEN_FILE` ayarlayın. İlk pencereyi açık bırakın. Adres ve SHA256 satırı açılışı bildirir. Aynı kullanıcıyla ikinci bir PowerShell penceresinde aynı klasörden `.\ami-connect.exe pair` çalıştırın. Bu yöntem otomatik başlama veya asistan becerisi kurmaz. Durdurmak için ilk pencerede Ctrl+C kullanın.

### macOS ve Linux

Mac’te oturum açmış kullanıcı, Linux’ta etkin bir systemd kullanıcı oturumu gerekir. Asistanı çalıştıran kullanıcıyla çalışın. `sudo` kullanmayın. Genel paket Apple Silicon Mac için noter onayı olmayan bir ikili içerir. Diğer sistemlerde hazır çalıştırılabilir `ami-connect` yoksa kurucu Rust 1.89 veya üstü ve Cargo ile derler.

A seçeneğinde aşağıdaki örneği kullanın. Hermes için ilk satırda `API_SERVER_KEY_FILE` ve kendi Hermes dosyanızı, son satırda `bash install.sh hermes` kullanın. Kurucu eksik dosya yollarını Türkçe sorabilir. Anahtarın kendisini yazmayın.

```bash
export OPENCLAW_GATEWAY_TOKEN_FILE="$HOME/Secrets/openclaw.txt"
export AMI_SPEECH_KEY_FILE="$HOME/Secrets/speech.txt"
bash install.sh openclaw
```

B seçeneğinde örnek kurulum aşağıdadır. Geçidinizdeki sağlayıcıya göre son satırı değiştirin.

```bash
export AMI_VOICE_URL="http://127.0.0.1:9000/ami/voice"
export AMI_VOICE_TOKEN_FILE="$HOME/Secrets/gateway.txt"
bash install.sh openclaw
```

Kurucu başlangıç hizmetini ve asistan becerisini kurar. Başarı mesajı “Geçit çalışıyor” ile başlar. Yeni, özel bir asistan oturumunda “AccessiMind cihazımı eşleştir” deyin. Alternatif olarak aynı kullanıcıyla özel bir terminalde aşağıdaki komutu çalıştırın.

```bash
~/.local/share/accessimind-connect/ami-connect pair
```

### Uzak sunucu veya VPS

Kalıcı hizmet çalıştırabilen bir sunucu, alan adı, geçerli ve güvenilir TLS sertifika zinciri ve hizmet hesabının okuyabildiği özel anahtar gerekir. Yalnızca statik sayfalar yayınlayan bir barındırma hizmeti yeterli değildir. DNS’i ayarlayın. Sunucuda A veya B değişkenlerini tanımladıktan sonra ilk kurulumda yerel kurulum komutu yerine örneği uyarlayın.

```bash
bash install.sh hermes --public-url https://voice.example.org:18799 \
  --cert /srv/tls/fullchain.pem --key /srv/tls/privkey.pem
```

OpenClaw için `hermes` yerine `openclaw` yazın. Örnekte kartın TCP 18799’a erişmesi gerekir. Dış port farklıysa o portu Connect’in 18799 portuna yönlendirin. Asistanın sohbet API’sini özel ağda tutun. Uzak kurulumda mDNS keşfi kapalıdır. Sertifika yenilendiğinde hizmeti yeniden başlatın.

<a id="pair"></a>

## 4. Connect ile eşleştirme

**Üç farklı kod vardır.** Kartın panel PIN’i, Bluetooth kurulum kodu ve Connect eşleştirme kodu ayrı amaçlar taşır. Burada yalnızca sunucunun `pair` komutundan veya özel asistan oturumundan aldığınız dört rakamı kullanın. Sunucudaki **Kimlik / ID** satırındaki 12 karakter yalnızca karşılaştırma içindir.

Kod bir kez kullanılabilir ve beş dakika geçerlidir. Baştaki sıfırları koruyun. Üç hatalı deneme veya yeni kod üretimi önceki kodu geçersiz kılar. Rakamlar kartta seslendirilir. Özel bir ortamda çalışın. Aşağıdaki iki yöntemden biri yeterlidir.

### Panelden

1. **Yapay zekâ → AccessiMind Connect** bölümünü açın.
2. **Yerel ağda** kart ve sunucuyu aynı özel IPv4 alt ağına bağlayın. **Ağdaki sunucuları bul** düğmesine basın. Odak ilk sonuca gelir. Sağlayıcı ve adresi kontrol edip doğru eşleştirme düğmesini seçin. Sunucunun 12 karakterli kimliğini paneldeki parmak iziyle karşılaştırın. Eşleşirse **Parmak izleri aynı** kutusunu işaretleyin. Farklıysa **Eşleştirmeyi iptal et** düğmesini kullanın.
3. **Uzak sunucuda** arama yerine **Uzak sunucu adresi kaydet** bölümünü açın. Sağlayıcıyı seçin. Yalnızca `https://voice.example.org:18799` gibi HTTPS alan adı ve port girin. Terminalde görünen `/ami` kısmını eklemeyin. IP adresi kabul edilmez. Port girmezseniz 443 kullanılır. **Adresi karta kaydet** düğmesini seçin. Odak kayıtlı sunucuya geldiğinde Enter ile eşleştirmeyi başlatın.
4. Dört rakamı girin ve **Eşleştir** düğmesine basın. Mevcut bir bağlantı varsa değişiklik onayını dikkatle okuyun. Başarıyla eşleşen sağlayıcı etkinleşir. Odak bağlantı testine gelir.

### Kartın tuşlarıyla

1. Ana menüye dönmek için H kullanın. **Yerel** arama için Boşluk, **4 → 6** veya **5 → 1** kullanın. Bulunan en fazla altı sunucudan doğru numarayı seçin. Enter ile ilerleyin. **Uzak** bağlantı için önce panelde yukarıdaki 3. adımla adresi kaydedin. Kartta **4 → 7** ile kayıtlı adresi açın.
2. Yerelde seslendirilen kimliği sunucudaki 12 karakterle karşılaştırın. Uzakta alan adını doğrulayın. Boşluk ile tekrar dinleyin. Uyuşmuyorsa H ile çıkın. Uyuşuyorsa Enter ile ilerleyin.
3. Dört rakamı girin. Sil son rakamı kaldırır. H vazgeçer. Enter ile onaylayın. “Eşleştirme tamamlandı. Asistan etkin.” anonsunu bekleyin.
4. Kartta **4 → 8** veya panelde **OpenClaw bağlantısını sına** ya da **Hermes bağlantısını sına** ile yetkiyi kontrol edin. Bu test yalnızca eşleşmiş Connect profili içindir. Mikrofonu, asistanı ve ses hizmetini birlikte sınamak için [kısa bir soru sorun](#talk).

<a id="manual"></a>

## 5. Özel HTTPS ses geçidini elle ekleme

Bu adımı yalnızca geçit yöneticiniz ses protokolünü destekleyen bir sunucu ve geçit anahtarı verdiyse kullanın. Connect ile eşleştirdiyseniz [ilk soruya](#talk) geçin.

1. **Yapay zekâ → Sağlayıcı bağlantıları** bölümünde OpenClaw veya Hermes’i seçin.
2. İlgili sağlayıcının alanlarına sunucu adı, port, temel yol ve geçit anahtarını girin. Örneğin `https://voice.example.org:8443/ami/voice` için sunucu `voice.example.org`, port `8443`, temel yol `/ami` olur. Kart ses isteğinde `/voice` ekler. Genel paketin güvenebileceği bir HTTPS sertifikası kullanın.
3. **Sağlayıcıları kaydet** düğmesini seçin. Sunucu, port veya yol değişirse yeni anahtar gerekir. OpenAI API anahtarını burada kullanmayın. Sohbet API’si tek başına ham ses isteğini karşılamaz.

<a id="talk"></a>

## 6. İlk sesli soru ve web araması

1. **1 → 3** ile etkin asistanı dinleyin. Gerekirse H ile ana menüye dönün. Yapılandırılmış bir sağlayıcıyı **4 → 1** OpenAI, **4 → 2** OpenClaw veya **4 → 3** Hermes ile seçin.
2. Üst düğmeyi veya **4 → 4** seçeneğini kullanın. “Dinliyorum” anonsu bitince “Bir cümleyle günaydın de.” gibi kısa bir soru sorun.
3. Üst düğmeyle veya Enter ile gönderin. Kayıt en fazla 8 saniyedir. İptal etmek için Sil kullanın. Gönderim başladıktan sonra iptal, iletilmiş veriyi geri alamaz.
4. Yanıtı dinleyin. İşlem sırasında kart HTTPS panelini geçici olarak durdurur. Yanıt bitince gerekirse paneli yeniden açın. Harici asistanın yanıt dili kendi ayarlarına bağlıdır.

**W** veya **4 → 5** ile web araması isteyin. Doğrudan OpenAI kullanımında önceki arama davranışı korunur. OpenClaw veya Hermes için kartı güncel AccessiMind Connect ile eşleştirin ve sunucudaki asistana web aracı erişimi verin. “Bugün Antalya’da hava durumu nasıl?” diye sorun. OpenAI modunda hava durumu gibi bazı sorular normal konuşmada da aramayı tetikleyebilir. Şehir sorulursa üst düğmeyle şehir adını da içeren yeni bir soru kaydedin. Panelde **Yapay zekâ → Geçici geçmiş** altında varsa kaynakları inceleyin.

Connect, OpenClaw veya Hermes Agent’a web aracı kullanmasını ve kaynak bağlantısı eklemesini söyler. Yanıtta URL biçiminde bir bağlantı arar. Bu kontrol arama yapıldığını veya bilginin doğru olduğunu kanıtlamaz. Özel ses geçidi kullanıyorsanız web uç noktalarını ayrıca yapılandırın. Üst düğmeyle normal konuşma değişmez.

Özel geçitte `AMI_VOICE_URL` normal konuşma için `/voice` ile bitmelidir. Aynı yol önekinde Türkçe için `/voice-web`, İngilizce için `/voice-web-en` ekleyin. Örneğin `/ami/voice` için `/ami/voice-web` ve `/ami/voice-web-en` gerekir. İki uç nokta da `POST` ile ham PCM16 LE, mono, 16 kHz ses almalı ve başarı durumunda aynı biçimde ses döndürmelidir. Kaynak yoksa HTTP 424, web araması desteklenmiyorsa HTTP 501 döndürün.

<a id="help"></a>

## 7. Sorun giderme ve erişimi kaldırma

- **Sunucu bulunamadı.** Önce geçidin çalıştığını doğrulayın. Aynı ağdaki cihazların birbirine ulaşabildiğini, mDNS duyurularını ve TCP 18799 erişimini kontrol edin. Misafir ağı ve istemci yalıtımı keşfi engelleyebilir. Uzak kurulumda adresi elle kaydedin.
- **Kod reddedildi.** Sunucu ve sağlayıcıyı yeniden seçin. Tek bir yeni kod üretip baştaki sıfırları koruyarak girin. Yerel sunucunun IP’si veya sertifikası değiştiyse kimliği tekrar doğrulayıp yeniden eşleştirin. Bilinmeyen kimlik değişikliğini onaylamayın.
- **Yetki testi geçti ama ses yok.** Önce üst düğmeyle kısa bir soru sorun. Sohbet API’sinin yanıtını, iki ayrı anahtar dosyasını, ses modeli erişimini ve hizmet günlüklerini kontrol edin. Geçit kullanıyorsanız ham PCM biçimini denetleyin. Panelde “Anahtar kayıtlı” mesajı sağlayıcı hesabını sınamaz.
- **Arama başarısız.** Önce normal sesli soruyu sınayın. Ardından W ile şehir ve tarih belirterek yeniden deneyin. HTTP 424 alırsanız kaynağı ve web aracını, HTTP 501 alırsanız Connect sürümünü ve geçit yollarını kontrol edin.
- **Hizmet başlamıyor.** Kullanıcı hesabını, dosya izinlerini ve port çakışmasını kontrol edin. Mac’te `launchctl print gui/$(id -u)/org.accessimind.connect`, Linux’ta `journalctl --user -u ami-connect.service` kullanın. Windows’ta ilk terminali kontrol edin. Günlükleri paylaşmadan önce özel bilgileri kaldırın.

### Kartı değiştirme veya kaybetme

1. Sunucuda eşleşmeleri listeleyin ve doğru cihazın kimliğini belirleyin. Aşağıdaki örneklerde `DEVICE_ID` yerine **list** çıktısındaki ilgili cihaz kimliğini yazın. Bu değer eşleştirme kodundan ve 12 karakterli sunucu kimliğinden farklıdır.
2. Yalnızca belirlediğiniz cihazın yetkisini kaldırın ve listeyi tekrar kontrol edin. Kart elinizdeyse panelde **Yapay zekâ → AccessiMind Connect** altında ilgili **eşleşmesini kaldır** düğmesini kullanın. Panelde kaldırma yalnızca kart profilini siler.
3. Kart kaybolduysa ayrıca kartta saklanan OpenAI ve özel geçit anahtarlarını ilgili hizmetlerde iptal edin. Erişimi etkilenebilecek diğer hesap ve ağ bilgilerini gözden geçirin.

**Windows**

```powershell
.\ami-connect.exe list
.\ami-connect.exe revoke DEVICE_ID
```

**macOS / Linux**

```bash
~/.local/share/accessimind-connect/ami-connect list
~/.local/share/accessimind-connect/ami-connect revoke DEVICE_ID
```

[Kuruluma dön](kurulum.md) · [Günlük kullanım](kullanim.md)
