# PED — Personal Device kullanım kılavuzu

**AccessiMind OS 0.6.0-dev · Genel paket · M5Stack Cardputer-ADV**

[Genel paketi indir](https://github.com/sarperarikan/PED-Personal-Device/releases/tag/v0.6.0-dev) · [English user guide](../en/user-guide.md) · [İlk kurulum](kurulum.md) · [Yapay zekâ ve eşleştirme](yapay-zeka.md)

Bu kılavuz kart açıldıktan sonraki kullanımı anlatır. İlk kez kullanıyorsanız önce bir dili seçip kurulum sihirbazını tamamlayın. Tuşları ve menü adlarını ağ bağlantısı olmadan da dinleyebilirsiniz. SD kart isteğe bağlıdır.

## İlk deneme ve gezinme

**5 → 4 → 1** yazdığımızda tuşlara sırayla basın. Bu bir tuş birleşimi değildir. Menü numaraları kart içindir. Tarayıcı panelinde aynı işi yapmak için adı verilen bölümü ve düğmeyi seçin.

- **Çift basma açıkken** her numaraya iki kez basın. İlk basışta seçeneği duyarsınız. Tuşu bırakıp üç saniye içinde yeniden basınca seçenek açılır. Başka tuşa basmak bekleyen çift basışı keser. Bir numaraya bir kez basıp ardından Enter'a iki kez basmak da seçeneği açar.
- **Çift basma kapalıyken** numaraya bir kez basın ve Enter ile açın. H, Sil, ses tuşları ve üst düğme gibi doğrudan komutlar tek basışta çalışır.
- **Sil (Del)** bir düzey geri gider. Alt menüden ana menüye çıkınca “Ana menüye dönülüyor” anonsundan sonra önceki seçiminizi duyarsınız.
- **H** menülerden doğrudan ana menüye döner. Çift basmada ilk H “Ana menü”, ikinci H “Ana menüye dönülüyor” der. Kurulum sihirbazında H, henüz kaydetmediğiniz seçimleri iptal eder.
- **+ veya =** sesi artırır, **−** azaltır. Düzey yüzde 5 ile 100 arasında beşer puan değişir.

**Alıştırma** — Çift basma açıkken 1'e iki kez basın. “Ana sayfa” anonsunu bekleyin. 1'e yeniden iki kez basın. Pil düzeyini duyduğunuzda H'ye iki kez basın. Bu alıştırmada hiçbir ayar değişmez. Ana sayfa, ana menüdeki ilk bilgi ekranıdır.

## 1. Ana sayfa ve yönetim paneli

**1 → 1** pil düzeyini, **1 → 2** kablosuz ağın açık veya kapalı olduğunu, **1 → 3** etkin asistanı, **1 → 4** sürüm ve bellek bilgisini, **1 → 5** panel adresini okur.

**Güncel kart yazılımı gerekir.** v0.6.0-dev indirmesini kullanıyorsanız **9** ile kartın seslendirdiği HTTPS adresini açın.

1. Kartla aynı yerel ağda <https://accessimind/> adresini açın. Ad bulunamazsa <https://accessimind.local/> adresini deneyin. İki ad da bulunamazsa **9** ile IP adresini dinleyip `https://` ifadesinin sonuna yazın. Panel kapalıysa önce Wi-Fi bağlantısını denetleyin.
2. [Kurulum kılavuzundaki](kurulum.md#panel) adımları izleyerek sertifika parmak izini USB üzerinden doğrulayın. Eşleşmezse giriş yapmayın.
3. Kartta **0** veya **P** ile dört rakamlı yönetim kodunu dinleyin. Baştaki sıfırlar dahil tüm rakamları girin. Başkaları duyabiliyorsa kodu seslendirmeyin.
4. Panelde **Ana sayfa** üzerinden sinyal, çalışma süresi ve donanım bilgilerine bakın. Kod 15 dakika geçerlidir. Beş hatalı girişten sonra bir dakika bekleyip kodu yeniden dinleyin.

Paneldeki **Sesli menü** tarayıcıyı, **Ayarlar → Ses ve erişilebilirlik → Kartta sesli yönlendirme** kartın hoparlörünü yönetir. Ekran okuyucunuz konuşuyorsa tarayıcıdaki ikinci sesi kapalı tutabilirsiniz.

## 2. Dosya yöneticisi

**2 → 1** dahili depolamayı, **2 → 2** SD kartı açar. Her sayfada en çok altı öğe bulunur. İlk öğe seçilir. **1–6** ile sayfadaki öğeyi seçip açın. **7** önceki, **8** sonraki sayfadır. Sil üst klasöre döner. Çok sayıda dosya tek listeye sığmazsa dosyaları küçük klasörlere ayırın.

### Bir dosyayı bilgisayardan karta taşıma

1. Basit bir metin dosyası oluşturun. Örneğin `not.txt` içine `Merhaba` yazın.
2. Panelde **Dosyalar → Dahili** seçin. İsterseniz **Yeni klasör adı** alanına `Notlar` yazın, **Klasör oluştur** düğmesine basın ve klasörü açın.
3. **Seçili klasöre dosya yükle** ile dosyayı seçin. **Dosyayı yükle** düğmesine basın. Üst sınır dosya başına **64 KiB**. Aynı adlı dosya varsa yeni bir ad seçin.
4. Dosyanın yanındaki **Oku** ile içeriği denetleyin. Kartta **2 → 1** üzerinden aynı klasörü ve dosyayı açın. Listeyi yenilemek için klasörden çıkıp tekrar girin.

### Dosya türleri ve sınırlar

- Kart en fazla **4 KiB** boyutundaki kısa metinleri açar. Ekran bir bölümünü gösterir. Sesli önizleme baştaki Latin harfleri ve rakamları sınırlı olarak heceler. Tam metni okumak için paneli ve ekran okuyucunuzu kullanın.
- Kart **8–48 kHz, 16 bit PCM, mono veya stereo WAV** çalar. Panelde dosyanın yanındaki **Kartta çal** düğmesini kullanabilirsiniz.
- **Ön izle ve indir** ile tarayıcınızın desteklediği fotoğraf, ses ve videoları açın. PDF, Office belgeleri ve arşivler için **İndirmeye hazırla** düğmesini, ardından dosya adıyla sunulan indirme bağlantısını kullanın. Uygun programı bilgisayarda veya telefonda açın.
- **Sil** kalıcıdır. Önce yedek indirin ve onay penceresindeki yolu okuyun. Klasör yalnızca boşsa silinir.

**Dahili alan açılamıyorsa** mevcut dosyalarınızı koruyun. **Dahili depolamayı başlat** işlemini yalnız yeni ve boş bir veri bölümü için kullanın. Yazılım boş olmayan bir bölümü başlatmayı reddeder. Bu işlem yazılım yükleme ve SD kart biçimlendirmeden ayrıdır. Kayıp dosyaları kurtarmak için biçimlendirme yapmayın.

## 3. Uygulamalar

### 3 → 1 · Kızılötesi kumandalar

Kart NEC komutlarını gönderir. Alıcısı olmadığı için eski kumandadan tuş öğrenemez.

1. Kontrol edeceğiniz cihazın belgesinden NEC adresini ve komutunu bulun. Panelde **Uygulamalar** bölümüne girin.
2. Örneğin `Salon TV ses azalt` gibi ayırt edici bir tuş adı yazın. Ad en fazla 40 bayt olabilir. Adresi 0–65535, komutu 0–255 arasında ondalık sayı olarak girin.
3. **Tuşu kaydet** düğmesine basın. Aynı ad mevcut kaydı günceller. En çok 16 işlev saklanabilir.
4. Kartın vericisini hedefe yöneltin. **3 → 1** üzerinden kaydı açın veya panelde **Kayıtlı tuşları getir** ve **Gönder** seçeneklerini kullanın. “Gönderildi” anonsu kartın komut gönderdiğini bildirir. Hedef cihazın tepkisini ayrıca kontrol edin. Panelden kaydı düzenleyebilir veya silebilirsiniz.

### 3 → 2 · Lua uygulamaları

1. Paketteki `merhaba.lua` dosyasını panelden **Dahili** alanın köküne yükleyin. **Oku** ile kaynağı inceleyin.
2. Kartta **3 → 2** yolundan dosyayı seçip açın. Çalıştırma sorusunu duyduğunuzda Enter ile onaylayın. Çift basma açıksa Enter'a iki kez basın.
3. Örnek betiğin çıktısında `AccessiMind OS` ve toplam olarak `15` bulunur. SD kartta veya başka bir klasördeki betiği **Dosyalar** bölümünden bulup **Çalıştır** ile onaylayabilirsiniz.

Betikler kendiliğinden başlamaz. Yalnız güvendiğiniz kaynakları çalıştırın. Kaynak boyutu 8 KiB, bellek 32 KiB, çıktı 1 KiB ve komut bütçesi 50.000 ile sınırlıdır. `print` ve `say` metin çıktısı üretir. Betiklere doğrudan ağ, dosya sistemi, modül yükleme veya cihaz anahtarlarına erişim verilmez.

### 3 → 3 · Bulut erişimi

Kart sizi panele yönlendirir. Bu sürüm açık TLS yükseltmesi kullanan **FTPS** sunucularından içe aktarır. Düz FTP, SFTP ve Google Drive bağlantısı sunulmaz.

1. **Uygulamalar → Bulut dosyaları** altında protokol eklemeden sunucunun alan adını, portu (varsayılan 21), kullanıcı adını ve `/` ile başlayan uzak dizini girin.
2. Parolayı en son girin. **Uzak dizini listele** düğmesini kullanın. Alt dizin seçerseniz parolayı tekrar girip listeleyin.
3. **İçe aktarma konumu** olarak Dahili veya SD kart seçin. Parolayı yeniden girin ve dosyanın **İçe aktar** düğmesine basın. En çok 8 KiB aktarılır. Sonucu seçtiğiniz alanın kökünde bulun. Parola kaydedilmez.

## 4. Yapay zekâ

**4 → 1** OpenAI, **4 → 2** OpenClaw, **4 → 3** Hermes profilini seçer. Önce ilgili profili yapılandırın. **4 → 6** veya **Boşluk** yerel asistan arar. **4 → 7** uzak eşleştirmeyi açar. **4 → 8** bağlantıyı sınar.

**4 → 4** veya üst düğmeyle kaydı başlatın. Konuşun. Üst düğme veya Enter ile gönderin, Sil ile iptal edin. Çift basma kuralı kayıt sırasında da geçerlidir. **W** veya **4 → 5** ile web araması isteyin. Doğrudan OpenAI kullanımında önceki arama davranışı korunur. OpenClaw veya Hermes için kartı güncel AccessiMind Connect ile eşleştirin ve sunucudaki asistana web aracı erişimi verin. Ses isteği sırasında panel geçici olarak kesilebilir. [Sağlayıcıları yapılandırma ve sınama](yapay-zeka.md)

## 5. Ayarlar

- **5 → 1** ağda asistan arar. **5 → 2** ses düzeyini okur. **5 → 3** Bluetooth klavye onayını açar.
- **5 → 4 → 1** çift basmayı, **5 → 4 → 2** sesli yönlendirmeyi, **5 → 4 → 3** ayrıntılı anonsları, **5 → 4 → 4** yüksek karşıtlığı değiştirir. **5 → 4 → 5** kurulum sihirbazını yeniden açar.
- **5 → 5** ayrıntılı anonslara, **5 → 6** yüksek karşıtlığa kısa yoldur. **5 → 7** ağ paylaşımını durdurur. **5 → 8** Bluetooth üzerinden Wi-Fi kurulumu için onay ister.

**Çift basmayı yeniden açma** — Tek basma etkinken ana menüden 5, Enter, 4, Enter, 1, Enter sırasını izleyin. Kart konuşmuyorsa panelde **Ayarlar → Ses ve erişilebilirlik** bölümünde ses düzeyini kontrol edin, **Kartta sesli yönlendirme** kutusunu işaretleyin ve **Tercihleri kaydet** düğmesine basın.

**Wi-Fi değiştirme** — Panelde **Ayarlar → Wi-Fi bağlantısı** bölümünden 2,4 GHz ağ adını ve parolayı girip **Ağı kaydet** seçin. Aynı ağda boş parola mevcut parolayı korur. Ağ değişirse yeni adresi 9 ile dinleyin.

**İnterneti paylaşma** — Kart Wi-Fi'ye bağlıyken **Ayarlar → Ağ paylaşımı** bölümünde 12–63 görünür ASCII karakterli, boşluk içermeyen benzersiz bir parola oluşturun. **Paylaşımı başlat** düğmesine basın. Güvendiğiniz cihazları `AccessiMind-Router` ağına bağlayın. IPv4 paylaşımı başlarken panel kesilebilir. İşiniz bittiğinde **Paylaşımı durdur** veya kartta **5 → 7** kullanın.

## 6. Kılavuz

Karttan **6 → 1** ile gezinme, **6 → 2** ile panel, **6 → 3** ile sesli asistan, **6 → 4** ile klavye ve kumanda yönergelerini dinleyin.

## 7. Hakkında

**7 → 1** sürüm bilgisini, **7 → 2** gizlilik hatırlatmasını okur. Karttaki ayar belleği bu sürümde şifrelenmez. Kartı başkasına devretmeden önce kayıtlı erişimleri kaldırın. Destek isterken parola, kod, ağ bilgisi veya API anahtarı göndermeyin.

## 8. Dil ve giriş

**8 → 1** Türkçe, **8 → 2** İngilizce seçer. **8 → 3** Türkçe Q Shift kısayollarını değiştirir. Panelden **Dil ve giriş** bölümünde seçim yapıp **Dil ve girişi kaydet** düğmesine basabilirsiniz.

### Bluetooth klavye kullanma

1. Windows, Android, iOS veya Linux cihazında Bluetooth ayarlarını açın. Kartta **8 → 4** veya **5 → 3** seçin. Bu aşamada H ana menüye, Sil önceki menüye döner. Enter ile onaylarsanız kart klavye modunda yeniden başlar.
2. **AccessiMind Keys** aygıtını seçin. Kart açılışta hazır olduğunu bildirir. Telefon altı rakam gösteriyorsa kartın okuduğu rakamlarla karşılaştırın. Yalnızca hepsi aynıysa kartta **Enter** ile onaylayın ve telefonda **Eşleştir** seçeneğine dokunun. Farklıysa kartta **Sil** ile reddedin ve telefonda iptal edin. Çift basma etkinse Enter ve Sil tuşlarına iki kez basın. Telefon kod giriş alanı açarsa o denemeye ait altı rakamı telefona girin. Önceki kodu kullanmayın. İstek sürüyorsa kart kodu on iki saniye sonra bir kez tekrarlar. Bağlantı kurulana kadar durumu veya geçerli kodu yeniden dinlemek için **1** tuşuna ya da üst düğmeye çift basın. Çift basma kapalıysa bir kez basın. Bağlandıktan sonra **1** normal yazı tuşudur. Kart eşleştirme hatasını ve bağlantı kesilmesini ayrı ayrı bildirir. Bağlı cihazın fiziksel klavye düzenini Türkçe için **Türkçe Q**, İngilizce için **İngilizce (ABD)** yapın.
3. Boş bir metin alanında her tuşa bir kez basın. H harf yazar. Bu modda yönetim paneli kullanılamaz.
4. Klavyeden çıkmak için üç saniye içinde Ctrl tuşuna tek başına üç kez basıp bırakın veya üst düğmeyi iki saniye basılı tutun. Kart normal modda yeniden başlar.

### Türkçe Q harfleri

Türkçe kısayollar açık ve Caps Lock kapalıyken değiştirici tuşları basılı tutup harfe bir kez basın.

| Tuş | Tek başına | Shift | Fn | Fn + Shift |
|---|---|---|---|---|
| I | ı | i | I | İ |
| U | u | ü | U | Ü |
| O | o | ö | O | Ö |
| G | g | ğ | G | Ğ |
| S | s | ş | S | Ş |
| C | c | ç | C | Ç |

Örneğin **gül** yazmak için G, Shift + U ve L tuşlarını sırayla kullanın. Kısayolları kapatırsanız Shift standart büyük harf işlevine döner.
