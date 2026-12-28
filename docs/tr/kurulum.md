# PED — Personal Device kurulumu ve ilk bağlantı

PED, AccessiMind OS ile çalışan kişisel cihaz projesidir. Kurulumda ve kartta AccessiMind adını duyacaksınız.

**0.6.0-dev · Genel paket · M5Stack Cardputer-ADV 8 MB · Windows x64**

[English setup guide](../en/setup.md) · [Kullanım kılavuzu](kullanim.md) · [Yapay zekâ kurulumu](yapay-zeka.md) · [Proje ana sayfası](../../README.md)

İlk kez kuruyorsanız veri aktarabilen bir USB-C kablosu ve parolalı bir 2,4 GHz Wi-Fi ağı hazırlayın. SD kart ve yapay zekâ hesabı olmadan kurulumu tamamlayabilirsiniz. Genel pakette hazır bir asistan profili bulunmaz.

- **Kartta başka bir yazılım varsa** [paketi indirip doğrulayın](#paket), sonra [yazılımı yükleyin](#yukleme).
- **Kart bu sürümle açılıyorsa** [USB kurulumuna geçin](#usb). Tekrar yükleme gerekmez.
- **Bilgisayar kullanmadan kart tercihlerini seçmek için** [sesli sihirbazı izleyin](#kart).
- **Kart ağa bağlıysa** [paneli açın](#panel). Bir sorunla karşılaşırsanız [sorun giderme adımlarına bakın](#yardim).

<a id="paket"></a>
## 1. İndirme ve doğrulama

1. [GitHub’da PED 0.6.0-dev sürümünü](https://github.com/sarperarikan/PED-Personal-Device/releases/tag/v0.6.0-dev) açın. **Assets** altında `PED-Personal-Device-0.6.0-dev.zip` dosyasını seçin. GitHub’ın otomatik oluşturduğu **Source code** arşivleri hazır Windows kurucusunu içermez.
2. İndirilenler klasöründe PowerShell açın. ZIP dosyasını çalıştırmadan önce şu komutu kullanın.

   ```powershell
   Get-FileHash -Algorithm SHA256 -LiteralPath .\PED-Personal-Device-0.6.0-dev.zip | Select-Object -ExpandProperty Hash
   ```

3. Çıktıdaki 64 karakterin tamamını, sürümün yayımlanmış SHA-256 değeriyle karşılaştırın. Özet listesi kullanıyorsanız aynı ZIP adının bulunduğu satırı seçin. Büyük küçük harf farkını yok sayabilirsiniz. Eşleşmiyorsa durun. Dosyayı güvenilir sürüm sayfasından yeniden indirin.
4. Dosya Gezgini’nde ZIP’i seçin. **Shift+F10** ile bağlam menüsünden **Tümünü ayıkla** seçeneğini açın. Her sürümü ayrı bir klasöre çıkarın ve **Genel** klasörünü açın. `Kur.cmd`, `AccessiMind.exe`, `SHA256SUMS` ve `installer-tools` aynı klasörde kalmalı. Çevrimdışı Türkçe kılavuzu açmak için `BASLA.html`, İngilizce kılavuz için `START.html` dosyasını kullanın.
5. İsteğe bağlı olarak bu klasörde PowerShell açıp aşağıdaki komutları çalıştırın. Bunlar karta yazmaz.

   ```powershell
   .\AccessiMind.exe --verify
   .\AccessiMind.exe --check
   ```

   İlk komut altı kurulum dosyasını paket içindeki özetlerle karşılaştırır ve algılanan ESP32 USB bağlantılarını listeler. İkincisi genel pakette “Genel paket. Profil yok.” yazmalıdır. Bu iki bağımsız kontrol varsayılan olarak Türkçe çalışır. ZIP özetini ayrıca kontrol edin. İç liste tek başına arşivin kaynağını kanıtlamaz.

<a id="yukleme"></a>
## 2. İlk yükleme veya sürüm güncelleme

**Veri kaybı riski.** Önce mevcut yazılımınıza geri dönmek için gereken dosyaları ve önemli belgelerinizi yedekleyin. Yükleyici önyükleyiciyi, bölüm tablosunu, başlangıç verilerini ve uygulamayı yazar. Tam bellek silme yapmaz. Uyumlu bölüm düzeninde eski ağ ve asistan ayarları kalabilir. Farklı düzenden geçerken veri korunacağını varsaymayın. Genel paketi yüklemek, karttaki kişisel bilgileri silmez ve fabrika ayarlarına döndürmez.

1. Kartın **M5Stack Cardputer-ADV 8 MB** olduğunu ürün etiketinden veya satın alma kaydından kontrol edin. USB kimliği, ESP32-S3 ve bellek boyutu tek başına modeli doğrulamaz.
2. Diğer ESP32 kartlarını ayırın. Seri monitörleri ve eski kurulum pencerelerini kapatın. Kartı açık durumda USB-C veri kablosuyla doğrudan bilgisayara bağlayın. Kurulum boyunca kabloyu bağlı tutun.
3. Ayıkladığınız klasörde `Kur.cmd` dosyasını seçip **Enter**’a basın. Windows konsolunda yanıtı yazıp **Enter** ile gönderin. Bilgisayar klavyesinde çift basma uygulanmaz. Ekran okuyucuyla istemi kaçırırsanız önceki satırı inceleme komutuyla tekrar okuyun.
4. Türkçe için **1**, İngilizce için **2** yazın. Tek uygun port bulunursa kurucu onu seçer. Port sorulursa Windows Aygıt Yöneticisi’nde **Bağlantı noktaları (COM ve LPT)** altında kartın COM numarasını bulun. Yüklemeye başlamadan önce kartı çıkarıp yeniden taktığınızda kaybolup gelen portu kontrol edebilirsiniz. Bluetooth seri portunu seçmeyin.
5. Sürüm ve portu dinleyin. Model ve port doğruysa Türkçe kurucuda büyük harflerle **EVET**, İngilizce kurucuda **YES** yazıp Enter’a basın. Emin değilseniz boş Enter ile yüklemeyi iptal edin.
6. Yazma ve doğrulamanın bitmesini bekleyin. “Yazılım doğrulandı. Kart açılıyor.” mesajından sonra kart yeniden başlar. Windows aracı yaklaşık on saniye bekler ve USB kurulumuna geçer. Bu aşamada kart sesli sihirbazı da başlatabilir. Seçimleri tek yerde tamamlayın.

**Güncelleme sonrası** kart kayıtlı tercihleri kullanıyorsa ilk kurulum sorularını atlar. Windows aracı kayıtlı dile geçebilir. Dili kalıcı değiştirmek için kartta **8 Dil ve giriş** bölümünü açın. Tercihleri yeniden gözden geçirmek için **5 Ayarlar → 4 Erişilebilirlik → 5 Kurulum sihirbazı** yolunu izleyin.

<a id="usb"></a>
## 3. Windows üzerinden ilk kurulum ve Wi-Fi

Yüklemeden sonra bu adım kendiliğinden başlar. Daha sonra yeniden açmak için `AccessiMind.exe` dosyasını çalıştırın, dili seçin ve kartın COM bağlantısını girin. Bu yol yazılımı tekrar yüklemez.

### İlk kullanım tercihleri

1. **Çift basma** sorusunda **1** veya boş Enter açık, **2** kapalı anlamına gelir.
2. **Sesli yönlendirme** için **1** veya boş Enter ile anonsları açık tutun. **2** menü ve tuş anonslarını kapatır.
3. Özeti dinleyin. **1** kaydeder, **2** iki tercihi yeniden sorar. Bu üç ekranda **0** ile kaydetmeden çıkıp karttan devam edebilirsiniz. Özet ekranında boş Enter kaydetmez.
4. “Dil ve erişilebilirlik ayarları kaydedildi.” mesajını bekleyin. Başka bir ekranda daha önce kaydettiyseniz karttaki ayarları kontrol edin.

### Ağa bağlanma

1. Kart çevrimdışıysa Türkçe istemde **E**, İngilizce istemde **Y** yazın. Boş Enter ağ adımını atlar. Kart zaten bağlıysa bu soru görünmez. Ağı panelde **Ayarlar** bölümünden değiştirebilirsiniz.
2. **2,4 GHz ağ adı** alanına ağ adını büyük küçük harfler ve boşluklarla birlikte yazın. Ardından parolayı girin. Windows aracı parolayı bilgisayardan otomatik almaz. Yeni ağ için ad 1–32 bayt, parola 8–63 bayt olmalı. Bazı Türkçe karakterler birden fazla bayt kullanır.
3. Parolanın konsolda görünmemesi normaldir. Özel bir yerde çalışın ve ekran okuyucunuzun yazdığınız karakterleri seslendirip seslendirmediğini kontrol edin.
4. Kartta kayıtlı ancak bağlanamayan bir ağı değiştiriyorsanız kartta **0** tuşunu etkinleştirin. Duyduğunuz dört rakamı baştaki sıfırlarla birlikte Windows’a girin. İlk ağ kaydında panel kodu istenmez.
5. “Wi-Fi bağlandı.” mesajını bekleyin. Kart hedef ağa bağlanıp IP adresi aldıktan sonra bilgileri kaydeder. Bilgisayar mevcut ağında kalabilir. Kurulum ayrı bir açık Wi-Fi ağı başlatmaz.
6. Konsolda panel adresi ve sertifika özeti göründüğünde pencereyi açık tutun. [Panel adımlarına geçin](#panel).

<a id="kart"></a>
## 4. Kartın sesli sihirbazı

**Varsayılan basma kuralı.** Bir tuşa basıp bırakın. Önizlemeyi dinleyin ve ilk basıştan itibaren üç saniye içinde aynı tuşa tekrar basın. Örneğin **5 → 4 → 5**, sırasıyla **5, 5**, **4, 4**, **5, 5** demektir. Başka bir tuş önceki çiftin bekleyişini iptal eder. Çift basma kapalıysa numaraya bir kez basıp **Enter** ile açın. Doğrudan kısayollara bir kez basın.

İlk açılışta veya **5 → 4 → 5** ile sihirbazı başlatın. Sihirbazın içindeyken önceki basma kuralı kaydedene kadar geçerlidir. **Boşluk** adımı tekrar okur, **Sil** önceki adıma geçer, **H** taslağı kaydetmeden ana menüye döner. İlk kurulum yarım kalırsa sonraki açılışta yeniden sorulur.

1. **Dil.** Türkçe için **1**, İngilizce için **2**.
2. **Çift basma.** Açık için **1**, kapalı için **2**.
3. **Sesli yönlendirme.** Açık için **1**, kapalı için **2**. Sihirbaz, menü sesi kapalıyken de seçimleri seslendirir.
4. **Bağlantı veya asistan.** O anda duyduğunuz seçenekleri kullanın.
   - Çevrimdışıysanız **1** daha sonra kurar, **2** kayıt sonrasında Bluetooth ağ kurulumuna geçer. USB ile devam edecekseniz **1** seçin.
   - Çevrimiçi ve asistansızsanız **1** erteler, **2** ağda arar, **3** panel kodunu okur, **4** uzak sunucu seçimine gider.
   - Asistan eşleşmişse **1** korur, **2** bağlantıyı sınar. Kayıtlı ama eşleşmemişse **1** korur, **3** panel kodunu okur.
5. **Onay.** Dili, çift basmayı, sesi ve sonraki işlemi dinleyin. **1** ile kaydedin. Seçtiğiniz bağlantı işlemi kayıttan sonra başlar.

**Örnek.** Çevrimdışı yeni bir kartta Türkçe, çift basma ve sesi açık tutup ağı sonra kurmak için her adımın anonsunu ayrı ayrı bekleyin. Beş adımda da **1** tuşuna iki kez basın. Ardından Windows’ta `AccessiMind.exe` ile ağı kaydedin.

<a id="bluetooth"></a>
## 5. Bluetooth üzerinden ağ kurulumu

**Windows için en kolay yol USB’dir.** Genel pakette Bluetooth üzerinden Wi-Fi bilgilerini yazan bir istemci bulunmaz. Bilgisayarın Bluetooth ayarlarından eşleştirmek tek başına ağ bilgilerini göndermez. Bu yolu uyumlu bir Bluetooth Low Energy (BLE) istemciniz varsa kullanın.

1. Kartta **5 Ayarlar → 8 Bluetooth ağ kurulumu** seçin. Onay ekranında **Enter** Bluetooth modunda yeniden başlatır. **Sil** geri döner, **H** ana menüye gider. **8 → 4** harf yazmak için kullanılan Bluetooth klavye modudur.
2. **AccessiMind-BT** aygıtını seçin. Kartta **1** ile altı haneli kodu dinleyin ve eşleştirme istemine girin.
3. Güvendiğiniz istemciden ağ adını ve parolayı gönderin. Kart bağlanmayı dener ve başarılı bağlantıda bilgileri kaydeder. İşlem bittiğinde normal moda yeniden başlar. **Sil** ile çıkabilirsiniz. Bu mod en fazla dört dakika açık kalır.
4. Bağlantıyı **9** ile kontrol edin. Adres yoksa USB yolunu kullanın.

İstemci geliştiriyorsanız BLE hizmeti `1cfe2000-6821-4baf-9ea8-4a176addec01`, okuma ve yazma karakteristiği `1cfe2001-6821-4baf-9ea8-4a176addec01` olarak tanımlıdır. Şifreli ve kimliği doğrulanmış bağlantıda `ssid` ile `password` alanlarını tek bir JSON nesnesi olarak gönderin. İleti en fazla 256 bayt olabilir. Ağ parolanızı bilinmeyen bir uygulamada paylaşmayın.

<a id="panel"></a>
## 6. HTTPS yönetim paneli ve giriş kodu

**Güncel kart yazılımı gerekir.** v0.6.0-dev indirmesini kullanıyorsanız **9** ile kartın seslendirdiği HTTPS adresini açın.

1. Telefonu veya bilgisayarı kartla aynı yerel ağa bağlayın. USB kablosu tek başına ağ bağlantısı sağlamaz. <https://accessimind/> adresini açın. Bu kısa ad, modeminiz DHCP ile bildirilen adları çözüyorsa veya Windows adı NetBIOS ile bulabiliyorsa çalışır. Ad bulunamazsa mDNS üzerinden <https://accessimind.local/> adresini deneyin. İki ad da bulunamazsa **9** ile IP adresini dinleyip `https://` ifadesinin sonuna yazın veya Windows USB aracındaki tam adresi kullanın.
2. Windows konsolunda **Enter** tarayıcıyı açar. Türkçe istemde **H**, İngilizce istemde **N** ile çıkabilirsiniz. Adresi elle giriyorsanız tarayıcının adres çubuğuna **Ctrl+L** ile ulaşabilirsiniz.
3. Yerel sertifika için bir uyarı çıkabilir. Tarayıcıdaki sertifika ayrıntılarında **SHA-256** parmak izini bulun. USB aracındaki 64 karakterle tamamını karşılaştırın. Harf büyüklüğünü, boşlukları ve ayırıcıları yok sayabilirsiniz. Doğrulayamıyorsanız veya eşleşmiyorsa giriş yapmayın. Adresi ve özeti USB aracından yeniden alın.
4. **Yönetim paneli** başlığını bulun. **Tab** ve **Shift+Tab** ile alanlar arasında ilerleyin. **Panel dili** listesinden giriş sayfasının dilini seçin. Girişten sonra cihazın kayıtlı dili kullanılır.
5. Kartta **0** veya **P** ile dört haneli panel kodunu dinleyin. Baştaki sıfırları koruyarak **Panel kodu** alanına yazın. **Oturum aç** düğmesini etkinleştirin. Bluetooth kodunu ya da asistan eşleştirme kodunu burada kullanmayın.
6. **Ana sayfa** bölümünde kartın durumunu kontrol edin. Panel sihirbazı açılırsa **Dil → Tuşlar ve ses → Bağlantılar → Onay** adımlarını izleyin. **İleri** ve **Geri** ile gezinin. **Kaydet ve bitir** tercihleri uygular. Bağlantı seçtiyseniz ilgili formda işlemi tamamlayın. **İptal** kaydetmeden kapatır.
7. **Yapay zekâ** bölümünde [asistanınızı yapılandırın](yapay-zeka.md). İşiniz bitince **Kilitle** düğmesini kullanın.

Kod son seslendirmeden itibaren 15 dakika geçerlidir. Süre dolmadan dinlerseniz aynı kod tekrar okunabilir. Panel girişten 15 dakika sonra kilitlenir. Beş yanlış girişte kod geçersizleşir. USB ve HTTPS aynı deneme sınırını kullanır. Bir dakika bekleyin, ardından **0** ile tekrar dinleyin.

<a id="yardim"></a>
## 7. Sorun giderme

- **Kart görünmüyor.** Başka bir veri kablosu ve doğrudan USB bağlantısı deneyin. COM numarasını yeniden kontrol edin. Seri bağlantıyı kullanan diğer uygulamaları kapatın.
- **Dosya özeti uyuşmuyor.** Kurulumu durdurun. Sürümü ayrı bir klasöre yeniden indirin ve doğrulayın. Eksik dosyaları başka bir sürümden kopyalamayın.
- **Yazılım doğrulandı ancak USB kurulumu açılmadı.** Kartın açılmasını bekleyin. Port değişmiş olabilir. Yeni COM numarasıyla `AccessiMind.exe` çalıştırın. Aşağıdaki örnekte `COM7` yerine kendi portunuzu yazın. Bu komut sürümü ve HTTPS durumunu okur.

  ```powershell
  .\AccessiMind.exe COM7 --status
  ```

- **Tek basışta yalnızca seçenek adı duyuluyor.** Aynı tuşu bırakıp üç saniye içinde yeniden basın. Süreyi aşarsanız baştan başlayın.
- **Ses kapalı.** Ana menüde **5 → 4 → 2** sesli yönlendirmeyi değiştirir. Alternatif olarak **5 → 4 → 5** ile sesli sihirbazı açıp sesi etkinleştirin.
- **IP adresi duyulmuyor.** Kart açıldıktan sonra bağlantı için bekleyin. Ağı, 2,4 GHz desteğini ve parolayı kontrol edin. USB aracından tekrar deneyin.
- **Panel açılmıyor.** **9** ile güncel adresi alın. Misafir ağı cihazlar arası erişimi engelleyebilir. Sesli istek veya dosya aktarımı bitene kadar bekleyin. Bluetooth modundan çıkın. “Header fields are too long” hatasında yeni bir özel tarayıcı penceresinde aynı doğrulanmış adresi açın.
- **Giriş reddediliyor.** **0** ile kodu yeniden dinleyin. Yeni IP veya yeniden başlatma sonrasında eski kodu kullanmayın. Beş yanlış deneme olduysa bir dakika bekleyin.
- **Daha fazla yardım gerekiyorsa** sürüm numarasını, kart modelini, Windows sürümünü, son başarılı adımı, bastığınız tuşları ve hata metnini paylaşın. Parolaları, PIN’leri, ağ adını, IP adreslerini, API anahtarlarını, kişisel dosyaları ve ham tanılama kayıtlarını paylaşmayın.

Sonraki adım olarak [kartı kullanmayı öğrenin](kullanim.md) veya [ilk asistanınızı bağlayın](yapay-zeka.md).
