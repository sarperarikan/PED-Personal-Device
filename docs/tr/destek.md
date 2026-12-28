# PED — Sorun giderme ve destek

[English](../en/support.md) · [Başlangıç](../../README.tr.md) · [Kurulum](kurulum.md) · [Kullanım](kullanim.md) · [Asistan](yapay-zeka.md)

Önce en son çalışan adımı belirleyin. Sırayla yalnızca bir değişiklik yapın. Bir kontrol başarılı olduğunda diğer adıma geçin. Çoğu bağlantı sorunu için kartı yeniden yüklemek gerekmez.

## Kart açılıyor ama tuşlar çalışmıyor

1. Harfler bilgisayara yazılıyorsa Bluetooth klavye modundasınız. Klavyeden çıkmak için üç saniye içinde Ctrl tuşuna tek başına üç kez basıp bırakın veya üst düğmeyi iki saniye basılı tutun. Kart normal modda yeniden başlar.
2. Menüde H tuşuna basıp bırakın. “Ana menü” duyarsanız üç saniye içinde H'ye yeniden basın. “Ana menüye dönülüyor” duyduğunuzda durun. Tek basma açıksa kısa önizleme yoktur.
3. **1 → 1** ile pil düzeyini dinleyin. Bir tuşun adını duymak ile işlemi başlatmak farklı adımlardır. Çift basmayı **5 → 4 → 1** ile değiştirebilirsiniz.
4. Anons yoksa + ile sesi artırın. Gerekirse panelin Ayarlar bölümünden sesli yönlendirmeyi açın. **5 → 4 → 2** mevcut ayarı tersine çevirir.

## Android klavyeyi bağlı gösteriyor ama harfler yazılmıyor

1. Android Bluetooth ayarlarında **AccessiMind Keys** yanındaki cihaz ayarlarını açın. **Metin girişi** seçeneği varsa etkinleştirin.
2. Boş bir nota dokunun. Kartta A tuşuna bir kez basıp bırakın. Çift basma, normal yazı tuşları için geçerli değildir.
3. Sorun sürerse yalnızca **AccessiMind Keys** eşleşmesini kaldırın ve [klavyeyi yeniden eşleştirin](kullanim.md). Kartla telefondaki altı rakamı karşılaştırın. Farklıysa onaylamayın.

## Windows kartı bulamıyor

- Veri kablosunu ve kartın gücünü kontrol edin. Kartı çıkarıp takınca Aygıt Yöneticisi’nde kaybolan ve yeniden beliren COM bağlantısına bakın.
- Seri monitörleri kapatın. Başka bir ESP32 bağlıysa ayırın. Windows’taki Bluetooth COM numarasını kullanmayın.
- Ayıklanan Genel klasöründe PowerShell açın. Aşağıdaki örnekte COM7 yerine kendi bağlantınızı yazın.

```powershell
.\AccessiMind.exe --verify
.\AccessiMind.exe COM7 --status
```

Yazılım sürümü görünüyorsa USB çalışıyor. Wi-Fi ayarı için `AccessiMind.exe` açın. Yazma işlemi yarıda kaldıysa model ve sürüm özetini yeniden doğrulayıp [yükleme adımlarına](kurulum.md#yukleme) dönün.

## Paneli açamıyorum veya kod reddediliyor

**Güncel kart yazılımı gerekir.** v0.6.0-dev indirmesini kullanıyorsanız **9** ile kartın seslendirdiği HTTPS adresini açın.

1. <https://accessimind/> bulunamazsa <https://accessimind.local/> adresini deneyin. İki ad da bulunamazsa **9** ile güncel IP adresini dinleyin. Kartın ve tarayıcının aynı yerel ağda olduğundan emin olun. Misafir ağı cihazları birbirinden ayırabilir.
2. Kartın adresini HTTPS ile açın. Parmak izini USB üzerinden karşılaştırın. Farklıysa hiçbir bilgi girmeyin. Ayrıntılar için [panel bağlantısına](kurulum.md#panel) bakın.
3. “Header fields are too long” hatasında aynı adresi özel pencerede deneyin. Eski site verilerini yalnızca bu adres için temizleyin.
4. **0** ile yeni panel kodunu dinleyin. Baştaki sıfırları koruyun. Beş hatalı denemeden sonra bir dakika bekleyin. Connect eşleştirme kodu ayrı bir işlemdir.

## Asistan yanıt vermiyor veya yanlış sağlayıcı yanıtlıyor

- **1 → 2** ile bağlantıya, **1 → 3** ile etkin asistana bakın. Önce kısa bir soru deneyin.
- Connect kullanıyorsanız **4 → 8** ile eşleştirme yetkisini sınayın. Başarılı sonuç ses hizmetinin de çalıştığını garanti etmez. Sunucudaki ses ve sohbet hizmetlerini ayrı ayrı kontrol edin.
- Konum isteyen bir soruda şehir adını belirtin. Web araması için **W** veya **4 → 5** kullanın. OpenClaw veya Hermes seçiliyse Connect sürümünü ve sunucunun web aracını kontrol edin. [Sağlayıcıya göre çözüm adımları](yapay-zeka.md#help).

## Dosyalar görünmüyor

Dahili bellek ve SD listesini ayrı ayrı açın. SD olmadan dahili bellek kullanılabilir. Başka bir yazılımdan kalan bölümü boş varsaymayın. Önemli dosyalarınız varsa biçimlendirmeyin. Önce yedek alın. Dosyanın görünmesi kartın o biçimi oynatabildiği anlamına gelmez. [Desteklenen biçimleri kontrol edin](kullanim.md).

## Sorun bildirme

[GitHub bildirim formunda](https://github.com/sarperarikan/PED-Personal-Device/issues/new/choose) modeli, sürümü, kartın dilini, çift basma durumunu, basılan tuşları, beklediğiniz ve duyduğunuz anonsları yazın. Ekran okuyucu kullanıyorsanız adını, sürümünü ve odağın nerede kaldığını ekleyin. Kişisel veri içeren kayıt veya ekran görüntüsü paylaşmayın. [Gizlilik ve güvenlik](../../SECURITY.md).
