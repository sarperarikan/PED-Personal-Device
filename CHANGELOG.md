# PED — Personal Device · 0.6.0-dev

[Release / Sürüm](https://github.com/sarperarikan/PED-Personal-Device/releases/tag/v0.6.0-dev) · [English](README.md) · [Türkçe](README.tr.md)

## Unreleased · Henüz yayımlanmadı

- **English** — Open the panel at <https://accessimind/> or <https://accessimind.local/> on the same network. If neither name resolves, press **9** for the IP address. Verify the new certificate fingerprint over USB. The v0.6.0-dev download still uses the IP address.
- **Türkçe** — Aynı ağda paneli <https://accessimind/> veya <https://accessimind.local/> adresinden açın. İki ad da bulunamazsa **9** ile IP adresini dinleyin. Yeni sertifikanın parmak izini USB üzerinden doğrulayın. v0.6.0-dev indirmesinde IP adresini kullanın.

- **English** — Fixed a Bluetooth keyboard startup crash. The card speaks pairing instructions, supports numeric comparison and restores keyboard notifications for bonded devices. If Android connects without typing, check **Text input** under **AccessiMind Keys**. Press and release Ctrl alone three times within three seconds to return to the main menu.
- **Türkçe** — Bluetooth klavye açılışındaki çökme giderildi. Kart eşleştirme adımlarını seslendiriyor, sayısal karşılaştırmayı destekliyor ve kayıtlı cihazlar için klavye bildirimlerini geri yüklüyor. Android bağlandığı hâlde yazamıyorsanız **AccessiMind Keys** altında **Metin girişi** seçeneğini kontrol edin. Ana menüye dönmek için üç saniyede Ctrl tuşuna tek başına üç kez basıp bırakın.

- **English** — W and 4 → 5 now capture and send speech for remote web searches. Connect distinguishes unsupported gateways from answers without sources. See [gateway integration](connect/VOICE.md). The board files here cover selected changes and require the full firmware project to build. The v0.6.0-dev download is unchanged.
- **Türkçe** — W ve 4 → 5 artık uzak web araması için sesi kaydedip gönderiyor. Connect, aramayı desteklemeyen geçitleri kaynaksız yanıtlardan ayırıyor. [Geçit entegrasyonunu](connect/VOICE.md) inceleyin. Buradaki kart dosyaları belirli değişiklikleri kapsıyor. Derleme için tam kart yazılımı projesi gerekiyor. v0.6.0-dev indirmesi değişmedi.

## English · First general preview

- Windows x64 USB installer, spoken setup wizard, switchable Turkish and English, optional double press and local HTTPS management.
- Eight numbered menus, battery and network status, internal and SD storage, NEC infrared commands, Lua applications, FTPS and optional Wi-Fi sharing.
- Direct OpenAI and Connect pairing for OpenClaw or Hermes. Provider and network configuration remain the owner's choice.
- Bluetooth keyboard confirmation with Enter. H cancels a pending mode change. Returning to the main menu has a distinct spoken prompt.

**Verification scope.** The package checks cover host tests, installer file hashes, general profile separation and guide links. Physical tests on the related personal build do not certify the public firmware. Bluetooth host compatibility, SD media, IR appliances, router behavior and third-party accounts vary by setup. This preview has no production reliability guarantee.

## Türkçe · İlk genel ön sürüm

- Windows x64 USB kurucusu, sesli kurulum sihirbazı, Türkçe ve İngilizce arasında geçiş, isteğe bağlı çift basma ve yerel HTTPS yönetimi.
- Sekiz numaralı menü, pil ve ağ bilgileri, dahili bellek ve SD kart, NEC kızılötesi komutları, Lua uygulamaları, FTPS ve isteğe bağlı ağ paylaşımı.
- Doğrudan OpenAI ve Connect üzerinden OpenClaw veya Hermes eşleştirmesi. Sağlayıcı ve ağ bilgilerini kullanıcı belirler.
- Bluetooth klavyeye geçiş için Enter ile onay. H bekleyen geçişi iptal eder. Ana menüye dönüş ayrı bir anonsla bildirilir.

**Doğrulama kapsamı.** Bilgisayardaki testler, yükleyici dosya özetleri, genel profil ayrımı ve kılavuz bağlantıları kontrol edilir. Kişisel sürümde yapılan fiziksel denemeler genel sürüm için donanım doğrulaması sayılmaz. Bluetooth uyumluluğu, SD kart, IR cihazları, ağ paylaşımı ve dış hizmetler ortama göre değişir. Ön sürümü kritik işlerde kullanmayın.
