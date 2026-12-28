# PED — Personal Device

[Türkçe](README.tr.md) · [English](README.md) · [Sürüm notları ve indirmeler](https://github.com/sarperarikan/PED-Personal-Device/releases/tag/v0.6.0-dev)

**M5Stack Cardputer-ADV için tuşlarla ve sesle yönetilen kişisel cihaz**  
AccessiMind OS 0.6.0-dev · Türkçe ve İngilizce · Geliştirme ön sürümü

PED ile bilgisayarı açmadan pil düzeyini dinleyebilir, bir notu okuyabilir, kayıtlı kızılötesi komutu gönderebilir veya başka bir cihaza Bluetooth klavyeyle yazabilirsiniz. İnternete bağlandığınızda kendi asistanınıza sesli soru sorabilirsiniz. Karttaki sesli menüler ve ilk kurulum için asistan hesabı gerekmez.

**[Windows x64 için genel paketi indir (ZIP)](https://github.com/sarperarikan/PED-Personal-Device/releases/download/v0.6.0-dev/PED-Personal-Device-0.6.0-dev.zip)** · [SHA-256 özetini al](https://github.com/sarperarikan/PED-Personal-Device/releases/download/v0.6.0-dev/SHA256SUMS)

Yalnızca **M5Stack Cardputer-ADV, ESP32-S3, 8 MB** için hazırlanmıştır. Kartın üstündeki model adını kontrol edin. Başka bir ESP32-S3 aynı USB kimliğiyle görünebilir. PED proje adıdır. Kart ve Windows aracı **AccessiMind** adını kullanır. Bu depo kart sürümünün kullanım belgelerini ve hazır genel paketini dağıtır.

**Henüz yayımlanmayan panel güncellemesi** · Aynı ağda paneli <https://accessimind/> veya <https://accessimind.local/> adresinden açın. İki ad da bulunamazsa **9** ile IP adresini dinleyin. Yeni sertifikanın parmak izini USB üzerinden doğrulayın. v0.6.0-dev indirmesinde IP adresini kullanın.

**Henüz yayımlanmayan klavye güncellemesi** · [Klavye kılavuzu](docs/tr/kullanim.md) sesli eşleştirmeyi ve Ctrl kısayolunu açıklıyor. v0.6.0-dev indirmesi bu değişiklikleri içermiyor.

**Henüz yayımlanmayan web araması düzeltmesi** · [OpenClaw veya Hermes ile W kullanımı](docs/tr/yapay-zeka.md) için güncel kart yazılımı, Connect ve uyumlu bir geçit gerekiyor. Bağlantıdaki v0.6.0-dev paketi bu değişikliği içermiyor.

## Nereden başlamalıyım?

- **İlk defa kuruyorum.** [İndirme, doğrulama ve ilk yükleme](docs/tr/kurulum.md) ile başlayın. Yükleme mevcut yazılımı değiştirir. Önce dosyalarınızı yedekleyin.
- **Kart açılıyor, menüyü öğrenmek istiyorum.** [Sekiz menü ve uygulamalı örnekler](docs/tr/kullanim.md) ile devam edin.
- **Kendi asistanımı bağlamak istiyorum.** [OpenAI, OpenClaw, Hermes ve AccessiMind Connect](docs/tr/yapay-zeka.md) seçeneklerine bakın. Genel paket hazır hesap, kişisel sunucu veya API anahtarı içermez.
- **Bir işlem çalışmadı.** [Belirtiye göre sorun giderme](docs/tr/destek.md) bölümünden kontrol edin. [Güvenli kullanım ve veri paylaşımı](SECURITY.md) sayfasındaki bilgileri gözden geçirin.

## İlk beş dakika

1. Veri taşıyan USB-C kabloyla kartı Windows bilgisayara bağlayın. ZIP'i doğrulayıp tamamını ayıklayın. **Genel** klasöründe **BASLA.html** çevrimdışı Türkçe kılavuzu açar.
2. İlk yükleme için `Kur.cmd` dosyasını çalıştırın. Model ve bağlantı noktasından emin olduktan sonra onaylayın. Yazılım zaten yüklüyse yalnızca `AccessiMind.exe` ile kuruluma dönün.
3. Türkçe için **1**, İngilizce için **2** seçin. İlk deneme için sesli yönlendirmeyi ve çift basmayı açık bırakın. Wi-Fi kurulumunda 2,4 GHz ağın adını ve parolasını kendiniz girin.
4. Ana menüye gelince **1** tuşuna iki kez basın. “Ana sayfa” anonsundan sonra **1** tuşuna tekrar iki kez basın. Pil düzeyini duyarsınız. **H** tuşuna iki kez basınca “Ana menüye dönülüyor” anonsu gelir.
5. Kart ağa bağlıysa **9** ile panel adresini dinleyin. Aynı ağdaki tarayıcıda HTTPS adresini açın. Sertifika parmak izini USB üzerinden doğrulayın. **0** ile dinlediğiniz dört haneli kodu panelde girin.

**Çift basma** açıkken kartta her tuşu bırakıp üç saniye içinde tekrar basın. Örneğin 8 → 2 için 8, 8, 2, 2 tuşlayın. Bilgisayar klavyesinde normal yazın. Kartta çift basma kapalıyken numarayla seçin, Enter ile açın.

## Hızlı başvuru

| Yapmak istediğim işlem | Kartta izleyeceğim yol |
| --- | --- |
| Bir düzey geri gitmek veya ana menüye dönmek | Sil veya H |
| Dili değiştirmek | 8 → 1 Türkçe, 8 → 2 İngilizce |
| Çift basmayı değiştirmek | 5 → 4 → 1 |
| Sesli yönlendirmeyi değiştirmek | 5 → 4 → 2 |
| Sihirbazı yeniden açmak | 5 → 4 → 5 |
| Bluetooth klavyeyi başlatmak | 8 → 4, ardından Enter ile yeniden başlatmayı onaylayın |
| Bluetooth klavyeden çıkmak | Üç saniye içinde Ctrl tuşuna tek başına üç kez basıp bırakın veya üst düğmeyi iki saniye basılı tutun |
| Yerel asistan aramak | Boşluk |
| Ses kaydı başlatmak ve göndermek | Üst düğmeyle başlatın, aynı düğmeyle gönderin |

## Bu sürümün sınırları

SD kart isteğe bağlıdır. Kızılötesi verici için bilinen NEC kodları gerekir. Bluetooth klavye ayrı bir çalışma modudur. Yerel paneli internete açmayın. Kartta saklanan kimlik bilgileri bu sürümde şifrelenmez. Ağ, ses ve yapay zekâ hizmetleri kendi ücret ve veri işleme koşullarına sahip olabilir.

[Sürüm kapsamı ve test notları](CHANGELOG.md) · [Hata bildirin](https://github.com/sarperarikan/PED-Personal-Device/issues/new/choose)
