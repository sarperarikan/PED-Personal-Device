# Security and privacy · Güvenlik ve gizlilik

[English guide](README.md) · [Türkçe kılavuz](README.tr.md)

## English

**[Send a private security report](https://github.com/sarperarikan/PED-Personal-Device/security/advisories/new)** if the problem could expose credentials, files or device access. Include the version, affected function, expected protection and a minimal example with fictitious data. Use public issues for ordinary setup questions.

- **Before installation** verify the ZIP checksum against the specific release. Back up files and recovery material. The firmware overwrites the bootloader and partition table. Installation does not guarantee erasure of earlier credentials.
- **On the card** Wi-Fi and provider credentials may remain in unencrypted flash storage. Keep physical control of the card. Before transfer or after loss, revoke provider keys and Connect access, change affected network credentials and arrange verified erasure before reuse.
- **On the network** keep the management panel on a trusted LAN. Compare the certificate fingerprint over USB before entering a PIN. Never forward the panel port to the internet. Treat the Bluetooth keyboard as a separate device and remove old pairings on shared computers.
- **During voice use** recordings and questions travel to the configured service. Connect may use separate transcription, chat and speech providers. Check their settings before speaking confidential information. See [AI data paths](docs/en/ai.md).
- **When reporting a problem** remove PINs, keys, credentials, device identifiers, network names, addresses, screenshots with personal data and raw logs.

## Türkçe

Kimlik bilgileri, dosyalar veya cihaza erişim etkilenebiliyorsa **[özel güvenlik bildirimi gönderin](https://github.com/sarperarikan/PED-Personal-Device/security/advisories/new)**. Sürümü, etkilenen işlevi, beklenen korumayı ve örnek verilerle en kısa tekrar adımlarını yazın. Genel kurulum soruları için açık bildirimleri kullanabilirsiniz.

- **Kurulum öncesinde** ZIP özetini ilgili sürümdeki değerle karşılaştırın. Dosyaları ve geri dönüş için gereken bilgileri yedekleyin. Yükleme önyükleyiciyi ve bölüm tablosunu değiştirir. Eski kimlik bilgilerinin silinmesi garanti edilmez.
- **Kartta** ağ ve hizmet bilgileri şifrelenmemiş flash bellekte kalabilir. Cihazı koruyun. Devir veya kayıp durumunda sağlayıcı anahtarlarını ve Connect erişimini iptal edin, etkilenen ağ parolalarını değiştirin. Yeniden kullanmadan önce verilerin güvenle silindiğini doğrulayın.
- **Ağda** paneli yalnız güvendiğiniz yerel ağda kullanın. PIN girmeden önce USB üzerinden sertifika parmak izini karşılaştırın. Panel portunu internete açmayın. Bluetooth klavyeyi ayrı bir cihaz olarak yönetin. Ortak bilgisayarlardan eski eşleştirmeleri kaldırın.
- **Sesli kullanımda** ses kayıtları ve sorular yapılandırılan hizmete gider. Connect yazıya çevirme, sohbet ve seslendirme için farklı hizmetler kullanabilir. Gizli bilgi söylemeden önce [yapay zekâ veri akışını](docs/tr/yapay-zeka.md) inceleyin.
- **Bildirimlerde** PIN, anahtar, parola, cihaz kimliği, ağ adı, adres, kişisel veri içeren ekran görüntüsü ve ham günlükleri çıkarın.
