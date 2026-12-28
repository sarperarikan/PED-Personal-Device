# AccessiMind Connect ses bağlantısı

Ayarlar, `ami-connect serve` işlemini çalıştıran Mac veya sunucuda yapılır. Kartın eşleştirme kodu ile asistan anahtarları ayrıdır. İki yoldan birini seçin.

## Hazır ses geçidiniz varsa

1. `AMI_VOICE_URL` değişkenini mevcut sunucunun tam ses adresine ayarlayın. Örnek olarak aynı makinede `http://127.0.0.1:9000/ami/voice` kullanılabilir. Connect'in kendi dinleme adresini girmeyin.
2. `AMI_VOICE_TOKEN_FILE` için sunucunun Bearer anahtarını içeren özel dosyanın yolunu girin. Özel sertifika otoritesi kullanıyorsanız `AMI_VOICE_CA_FILE` için PEM dosyasını seçin. URL'deki makine adı veya IP sertifikayla eşleşmeli.
3. Geçidin kullandığı asistana göre `ami-connect serve --provider openclaw` veya `ami-connect serve --provider hermes` çalıştırın. Bu modda asistanı geçit seçer. Connect ayrı bir ses hizmeti çağırmaz.

Geçit `POST` ile `application/octet-stream` biçiminde 16 kHz tek kanal, işaretli 16 bit küçük uçlu ham PCM almalı ve aynı biçimde HTTP 200 döndürmeli. Konuşma algılanmazsa HTTP 422 döndürebilir. Giriş 8 saniye, yanıt 60 saniye ile sınırlıdır.

## Asistana doğrudan bağlanmak için

`AMI_VOICE_URL` tanımlı olmasın. Kurulu asistanınız için aşağıdaki adımı uygulayın.

- **OpenClaw** için ağ geçidinde `gateway.http.endpoints.chatCompletions.enabled` ayarını açın ve ağ geçidini yeniden başlatın. `OPENCLAW_GATEWAY_TOKEN_FILE` sunucudaki anahtar dosyasını göstermeli. Varsayılan adres `http://127.0.0.1:18789/v1/chat/completions`, model `openclaw`. Yüksek yetkili işlemlerin sesle tetiklenmesini önlemek için sınırlı araçları olan bir asistan seçin. [OpenClaw HTTP kılavuzu](https://docs.openclaw.ai/gateway/openai-http-api)
- **Hermes** için Hermes yapılandırmasında `API_SERVER_ENABLED=true` ayarlayın, güçlü bir `API_SERVER_KEY` tanımlayın ve geçidi yeniden başlatın. Connect'in `API_SERVER_KEY_FILE` ayarı aynı anahtarı içeren dosyayı göstermeli. Varsayılan adres `http://127.0.0.1:8642/v1/chat/completions`, model `hermes-agent`. [Hermes API sunucusu](https://github.com/NousResearch/hermes-agent/blob/main/apps/docs/content/en/user-guide/messaging/open-webui.md)

Gerekirse tam sohbet adresini `AMI_AGENT_URL`, model adını `AMI_AGENT_MODEL` ile değiştirin. Connect her istekte tek bir kullanıcı mesajı gönderir. Ortak konuşma kimliği eklemez.

### Konuşmayı metne ve yanıtı sese dönüştürme

`AMI_SPEECH_KEY_FILE` değişkeni, asistandan farklı bir ses hizmeti anahtarına işaret etmelidir. Varsayılan hizmet OpenAI'dır. Bu yolu seçerseniz mikrofon kaydı ve asistanın yanıt metni OpenAI'a gönderilir. Ücret doğabilir. Kullanıcıya sesin yapay zekâ tarafından üretildiğini bildirin.

Yerel uyumlu bir hizmet için `AMI_SPEECH_BASE` değerini örneğin `http://127.0.0.1:8000/v1` olarak ayarlayın ve bu hizmete ait anahtarı kullanın. Yerel sunucu iki isteği de desteklemeli.

- `/audio/transcriptions` çok parçalı WAV yüklemesi alır ve JSON içinde `text` döndürür. `AMI_STT_MODEL` varsayılanı `gpt-transcribe`. [Ses tanıma kılavuzu](https://developers.openai.com/api/docs/guides/speech-to-text)
- `/audio/speech` JSON alır ve 24 kHz tek kanallı PCM16 LE döndürür. `AMI_TTS_MODEL` varsayılanı `gpt-4o-mini-tts`, `AMI_TTS_VOICE` varsayılanı `coral`. OpenAI bu modeli 6 Ocak 2027'de kapatacağını duyurdu. Sonrasında uyumlu yerel bir ses hizmeti veya hazır ses geçidi kullanın. Realtime farklı bir protokol gerektirir. [Ses üretimi kılavuzu](https://developers.openai.com/api/docs/guides/text-to-speech)

Ayarları yaptıktan sonra seçtiğiniz sağlayıcıyla `ami-connect serve --provider openclaw` veya `ami-connect serve --provider hermes` çalıştırın.

## Koruma ve kontrol

- Anahtar dosyaları yalnızca hizmet hesabına açık, tek satır düz metin olmalı. Alternatif olarak aynı değişkenin `_FILE` eki olmayan biçimiyle anahtarı işlem ortamından verebilirsiniz. İkisini birden tanımlamayın. Anahtarları komut satırına, kart profilinin içine veya Git deposuna yazmayın.
- Connect yalnızca `127.0.0.1` ve `[::1]` için HTTP kabul eder. Diğer adreslerde HTTPS gerekir. Yönlendirmeler ve ortam proxy'si devre dışıdır.
- Başlangıç denetimi yapılandırmayı kontrol eder. Anahtarın gerçekten geçerli olduğunu ve ses zincirinin çalıştığını kontrol etmek için eşleştirmeden sonra cihazdan kısa bir soru sorun. Asistandan yanıtlarını bir dakikadan kısa tutmasını isteyin.

## Web araması / Web search

**W** veya **4 → 5** ile web araması isteyin. Doğrudan OpenAI kullanımında önceki arama davranışı korunur. OpenClaw veya Hermes için kartı güncel AccessiMind Connect ile eşleştirin ve sunucudaki asistana web aracı erişimi verin. Connect, OpenClaw veya Hermes Agent’a web aracı kullanmasını ve kaynak bağlantısı eklemesini söyler. Yanıtta URL biçiminde bir bağlantı arar. Bu kontrol arama yapıldığını veya bilginin doğru olduğunu kanıtlamaz. Özel ses geçidi kullanıyorsanız web uç noktalarını ayrıca yapılandırın. Üst düğmeyle normal konuşma değişmez.

Özel geçitte `AMI_VOICE_URL` normal konuşma için `/voice` ile bitmelidir. Aynı yol önekinde Türkçe için `/voice-web`, İngilizce için `/voice-web-en` ekleyin. Örneğin `/ami/voice` için `/ami/voice-web` ve `/ami/voice-web-en` gerekir. İki uç nokta da `POST` ile ham PCM16 LE, mono, 16 kHz ses almalı ve başarı durumunda aynı biçimde ses döndürmelidir. Kaynak yoksa HTTP 424, web araması desteklenmiyorsa HTTP 501 döndürün.

Use **W** or **4 → 5** to request a web search. Direct OpenAI search works as before. For OpenClaw or Hermes, pair the device with an up-to-date AccessiMind Connect server and enable a web tool for the assistant on that server. Connect instructs OpenClaw or Hermes Agent to use a web tool and include a source link. It checks the reply for a URL in the expected format. A matching URL cannot prove that a search ran or that the answer is accurate. Custom voice gateways need separate web endpoints. Ordinary conversation with the top button is unchanged.

For a custom gateway, keep `AMI_VOICE_URL` ending in `/voice` for ordinary conversation. Under the same path prefix, add `/voice-web` for Turkish and `/voice-web-en` for English. For example, `/ami/voice` requires `/ami/voice-web` and `/ami/voice-web-en`. Both endpoints must accept `POST` requests containing raw PCM16 LE, mono, 16 kHz audio and return the same format on success. Return HTTP 424 for a missing source and HTTP 501 for unsupported web search.

### macOS Whisper + OpenClaw

TR — `web_voice.py` mevcut Python ses geçitleri için örnektir. Connect bu dosyayı kendiliğinden çalıştırmaz. Geçitte kimlik doğrulaması ve ses denetimleri tamamlandıktan sonra yalnız web isteklerini aşağıdaki işleve yönlendirin. Normal konuşma aynı kalır. Modelin verdiği bağlantının alan adı okunur. Bu işlem sayfanın içeriğini bağımsız olarak doğrulamaz.

EN — `web_voice.py` is an example for existing Python gateways. Connect does not run it automatically. After authentication and audio validation, dispatch only web requests as shown below. Keep the ordinary voice handler unchanged. The adapter reads a domain from the model's URL. It does not independently verify page contents.

```python
if self.path in ("/ami/voice-web", "/ami/voice-web-en"):
    from web_voice import web_response
    audio = web_response(self.server.pipeline, data, self.path.endswith("-en"), bridge.VoiceFailure)
```
