# PED — Personal Device · Voice assistants and AccessiMind Connect

AccessiMind OS 0.6.0-dev · General package · [Türkçe](../tr/yapay-zeka.md) · [Setup](setup.md) · [User guide](user-guide.md)

Complete [Wi-Fi and panel setup](setup.md) first. The general package has no preconfigured account. Choose where your recordings should go.

- **I have an OpenAI API key.** Start with [direct OpenAI](#openai). The device needs internet access. You can turn off your computer after setup.
- **I use OpenClaw or Hermes.** [Set up Connect](#connect), then [pair the device](#pair). Keep the assistant and bridge running. Even on a local network, your speech service may require internet access.
- **I already have a compatible voice gateway.** [Use it with Connect](#gateway) or [configure it manually](#manual).
- **My assistant is set up.** Jump to [your first voice request](#talk) or [troubleshooting](#help).

> **Privacy.** This version stores device settings in unencrypted persistent memory. Protect the device and key files. Keep the management panel off the public internet. Use a non-sensitive question for the first test. Limit the tools and accounts the assistant can access. Spoken replies use AI-generated voices.

## Reading the key sequences

**4 → 2** means open AI with 4 on the main menu, then select OpenClaw with 2. With double press on, press each physical key twice within three seconds. This includes Enter, the top button and each digit of the code. Two identical consecutive digits require four presses in total. In single-press mode, select a regular menu item with its number and open it with Enter. At the pairing prompt, enter the digits and confirm once at the end with Enter. Activate browser buttons only once.

<a id="openai"></a>

## 1. Direct OpenAI

1. Sign in to the device’s HTTPS panel. Open **AI** and find the **OpenAI** heading. Screen reader users can navigate by heading.
2. Enter your account’s key in **OpenAI API key**. The panel accepts 10–256 characters beginning with `sk-`. API usage may incur charges.
3. Optionally enter “Answer in English in two short sentences.” in **Assistant instructions**. The limit is 512 bytes. **Persistent notes** supports 1024 bytes. Some characters occupy multiple bytes. Your voice, instructions and notes are sent to OpenAI. Keep sensitive information out of these fields.
4. Activate **Save OpenAI settings**. “Key saved” means the device stored the key. [Ask a voice question](#talk) to check your account works.
5. Activate OpenAI with **4 → 1** on the device or **Provider connections → Active provider → OpenAI → Save providers** in the panel. Use **1 → 3** on the device to hear the active assistant.

Leave the key blank when editing other settings to keep it. Replacing it clears temporary history. Expand **Temporary history** to review questions, replies and any source links. Select **Clear temporary history** or **Remove OpenAI key and history** and save the OpenAI settings. Empty the instructions and persistent notes separately if you want to remove them. Removing a key from the device does not revoke it in your account.

<a id="connect"></a>

## 2. Prepare speech for OpenClaw or Hermes

Connect receives audio from the device and returns a spoken reply. Open the general package’s **connect** directory on the computer running your assistant. Choose one of the two paths below, then [start the service](#host) for your operating system. The device hosts its own management panel separately.

### A. Chat API plus a separate speech service

1. Enable your assistant’s chat API and confirm it works on the host. For **OpenClaw**, enable `gateway.http.endpoints.chatCompletions.enabled` on the gateway. For **Hermes**, configure `API_SERVER_ENABLED=true` and a strong `API_SERVER_KEY`. Restart the corresponding gateway. Check the equivalent settings for your installed version.
2. Put the assistant credential and a different speech service key in two separate files readable only by the service account. Use one plain-text line per file. Use only absolute file paths in commands. Do not set a variable and its `_FILE` variant together. Leave `AMI_VOICE_URL` unset for this path.
3. Pick the variable for your assistant from the table. The defaults refer to services on the computer that runs Connect.

| Assistant | Key file variable | Connect default endpoint | Model |
| --- | --- | --- | --- |
| OpenClaw | `OPENCLAW_GATEWAY_TOKEN_FILE` | `http://127.0.0.1:18789/v1/chat/completions` | `openclaw` |
| Hermes | `API_SERVER_KEY_FILE` | `http://127.0.0.1:8642/v1/chat/completions` | `hermes-agent` |

**Speech service.** `AMI_SPEECH_KEY_FILE` points to the separate speech credential. The default service is OpenAI. It receives the recording and the assistant’s reply text, which may incur charges. Connect sends one user message per chat request. Include any context you need in the question. Override the full chat endpoint with `AMI_AGENT_URL` and the model with `AMI_AGENT_MODEL` if needed.

For a compatible speech service, set `AMI_SPEECH_BASE` to a base URL such as `http://127.0.0.1:8000/v1`. The service must accept a WAV upload at `/audio/transcriptions` and return JSON with `text`. It must also accept JSON at `/audio/speech` and return 24 kHz mono PCM16 LE. Use `AMI_STT_MODEL`, `AMI_TTS_MODEL` and `AMI_TTS_VOICE` to select models and a voice available from your provider.

<a id="gateway"></a>

### B. Existing voice gateway

Set `AMI_VOICE_URL` to the full gateway endpoint, for example `http://127.0.0.1:9000/ami/voice`. Set `AMI_VOICE_TOKEN_FILE` to the gateway’s Bearer token file and optionally `AMI_VOICE_CA_FILE` to a private CA in PEM format. These settings replace option A. Never point Connect at itself.

The gateway must accept `POST` requests with raw 16 kHz mono signed 16-bit little-endian PCM as `application/octet-stream` and return HTTP 200 with the same audio format. Input is limited to 8 seconds and replies to 60 seconds. HTTP 422 can signal no speech. For either option, Connect accepts plain HTTP only on `127.0.0.1` and `[::1]`. Use HTTPS elsewhere. Omit credentials, query strings and fragments from URLs.

<a id="host"></a>

## 3. Start Connect

Local setup listens on TCP 18799 on all IPv4 interfaces by default. Restrict access to your trusted LAN in the firewall. Run commands in the package’s `connect` directory. Replace the example paths with your own private file paths. Choose one provider.

### Windows · PowerShell

Run this in the first PowerShell window for OpenClaw with a separate speech service.

```powershell
$env:OPENCLAW_GATEWAY_TOKEN_FILE = "$HOME\Secrets\openclaw.txt"
$env:AMI_SPEECH_KEY_FILE = "$HOME\Secrets\speech.txt"
.\ami-connect.exe serve --provider openclaw
```

For Hermes, run this instead.

```powershell
$env:API_SERVER_KEY_FILE = "$HOME\Secrets\hermes.txt"
$env:AMI_SPEECH_KEY_FILE = "$HOME\Secrets\speech.txt"
.\ami-connect.exe serve --provider hermes
```

For option B replace the two file variables with `$env:AMI_VOICE_URL` and `$env:AMI_VOICE_TOKEN_FILE`. Leave the first window open. Look for the listening address and SHA256 line. In a second PowerShell window under the same user, run `.\ami-connect.exe pair` from the same directory. This method does not configure automatic startup or install an assistant skill. Stop the process with Ctrl+C in the first window.

### macOS and Linux

Use a signed-in Mac user or an active systemd user session on Linux. Use the assistant’s account without `sudo`. The general package includes a non-notarized Apple Silicon Mac binary. Elsewhere the installer uses an executable `ami-connect` if present or builds from source using Rust 1.89 or later and Cargo.

Use this example for option A. For Hermes use `API_SERVER_KEY_FILE` and your Hermes file on the first line and `bash install.sh hermes` on the last. The installer may prompt for missing file paths in Turkish. “Dosyasının tam yolu” means the absolute file path. Never enter the key itself.

```bash
export OPENCLAW_GATEWAY_TOKEN_FILE="$HOME/Secrets/openclaw.txt"
export AMI_SPEECH_KEY_FILE="$HOME/Secrets/speech.txt"
bash install.sh openclaw
```

For option B, adapt the last line to your gateway’s provider.

```bash
export AMI_VOICE_URL="http://127.0.0.1:9000/ami/voice"
export AMI_VOICE_TOKEN_FILE="$HOME/Secrets/gateway.txt"
bash install.sh openclaw
```

The installer sets up a user service and an assistant skill. “Geçit çalışıyor” means the gateway is running. In a new private assistant session, say “Pair my AccessiMind device”. Alternatively, run this command in a private terminal under the same account.

```bash
~/.local/share/accessimind-connect/ami-connect pair
```

### Remote server or VPS

Use a host that can run a persistent service, a DNS name, a valid trusted TLS certificate chain and a private key readable by the service account. Static hosting alone cannot run Connect. Configure DNS. Set the option A or B variables on the host and adapt this command in place of the local installation command on first installation.

```bash
bash install.sh hermes --public-url https://voice.example.org:18799 \
  --cert /srv/tls/fullchain.pem --key /srv/tls/privkey.pem
```

Replace `hermes` with `openclaw` for OpenClaw. The device must reach TCP 18799 in this example. If the external port differs, forward it to Connect on 18799. Keep the assistant’s chat API private. Remote installation disables mDNS discovery. Restart the service after certificate renewal.

<a id="pair"></a>

## 4. Pair with Connect

**Keep the three codes separate.** The panel PIN, Bluetooth setup code and Connect pairing code serve different purposes. Here use only the four digits from the server’s `pair` command or your private assistant session. The 12 characters on the **Kimlik / ID** line are for comparison only.

The code is single-use and valid for five minutes. Keep leading zeros. Three failed attempts or generating another code invalidates the previous code. The device speaks the digits aloud. Work in private. Choose either method below.

### From the panel

1. Open **AI → AccessiMind Connect**.
2. **For a local server**, put the device and server on the same private IPv4 subnet. Activate **Find servers on the network**. Focus moves to the first result. Check the provider and address and choose the matching pairing button. Compare the server’s 12-character ID with the panel fingerprint. If they agree, select **The fingerprints match**. Otherwise activate **Cancel pairing**.
3. **For a remote server**, skip discovery and expand **Save a remote server address**. Select the provider. Enter just the HTTPS domain and port, such as `https://voice.example.org:18799`. Omit the `/ami` path printed by the terminal. IP addresses are rejected. The default port is 443. Choose **Save address on device**. Focus moves to the saved server. Press Enter to start pairing.
4. Enter the four digits and activate **Pair**. Review any prompt to replace an existing connection. Successful pairing activates the provider. Focus moves to the connection test.

### From the physical keyboard

1. Use H to return to the main menu. For **local** discovery, use Space, **4 → 6** or **5 → 1**. Select the appropriate server number from up to six results. Press Enter. For a **remote** connection, save the address first using panel step 3 above. On the device open the saved address with **4 → 7**.
2. For a local server compare the spoken ID with the 12 characters on the server. For a remote server verify the domain. Press Space to repeat. If anything differs, use H to exit. Otherwise press Enter.
3. Enter the four digits. Delete erases the last digit. H cancels. Confirm with Enter. Listen for “Paired. Assistant active.”
4. Verify authorization using **4 → 8** on the device or **Test OpenClaw connection** or **Test Hermes connection** in the panel. This test applies only to paired Connect profiles. [Ask a short question](#talk) to test the microphone, assistant and speech service together.

<a id="manual"></a>

## 5. Add a custom HTTPS voice gateway manually

Use this path only if your gateway operator supplies a compatible voice server and a gateway key. If you paired through Connect, skip to [your first question](#talk).

1. Open **AI → Provider connections** and select OpenClaw or Hermes.
2. Enter that provider’s server, port, base path and gateway key. For `https://voice.example.org:8443/ami/voice`, the server is `voice.example.org`, port `8443` and base path `/ami`. The device appends `/voice` for audio requests. Use an HTTPS certificate trusted by the general package.
3. Select **Save providers**. A new key is required when the host, port or path changes. Never use an OpenAI API key here. A chat API alone cannot handle raw audio.

<a id="talk"></a>

## 6. Your first voice request and web search

1. Check the active assistant with **1 → 3**. Return home with H if needed. Choose a configured provider with **4 → 1** for OpenAI, **4 → 2** for OpenClaw or **4 → 3** for Hermes.
2. Use the top button or **4 → 4**. Wait for the listening prompt to finish. Try “Say good morning in one sentence.”
3. Send with the top button or Enter. Recordings last up to 8 seconds. Use Delete to cancel. Cancellation cannot recall data already transmitted.
4. Listen for the reply. The device temporarily suspends its HTTPS panel during the request. Reopen it after playback if necessary. External assistants control their own reply language.

Use **W** or **4 → 5** to request a web search. Direct OpenAI search works as before. For OpenClaw or Hermes, pair the device with an up-to-date AccessiMind Connect server and enable a web tool for the assistant on that server. Ask “What’s the weather in Antalya today?” In OpenAI mode some questions, including weather, can also trigger a lookup during ordinary conversation. If prompted for a city, use the top button to record the question again including the city. Check **AI → Temporary history** in the panel for any source links.

Connect instructs OpenClaw or Hermes Agent to use a web tool and include a source link. It checks the reply for a URL in the expected format. A matching URL cannot prove that a search ran or that the answer is accurate. Custom voice gateways need separate web endpoints. Ordinary conversation with the top button is unchanged.

For a custom gateway, keep `AMI_VOICE_URL` ending in `/voice` for ordinary conversation. Under the same path prefix, add `/voice-web` for Turkish and `/voice-web-en` for English. For example, `/ami/voice` requires `/ami/voice-web` and `/ami/voice-web-en`. Both endpoints must accept `POST` requests containing raw PCM16 LE, mono, 16 kHz audio and return the same format on success. Return HTTP 424 for a missing source and HTTP 501 for unsupported web search.

<a id="help"></a>

## 7. Troubleshooting and revoking access

- **No server found.** Verify the bridge is running. Check whether local clients can reach each other, mDNS announcements are available and TCP 18799 is reachable. Guest networks and client isolation can prevent discovery. Save the address manually for remote installations.
- **Code rejected.** Select the server and provider again. Generate one new code and preserve leading zeros. If the local IP address or certificate changed, verify the identity and pair again. Never accept an unexplained identity change.
- **Authorization succeeds but there is no speech.** Try a short question with the top button. Check the chat API response, the two separate credential files, access to speech models and service logs. For an existing gateway check the raw PCM format. “Key saved” in the panel does not test your provider account.
- **Search fails.** First try an ordinary voice question. Then use W with an explicit city and date. For HTTP 424 check the source and web tool. For HTTP 501 check the Connect version and gateway routes.
- **Service fails to start.** Check the user account, file permissions and port conflicts. On Mac use `launchctl print gui/$(id -u)/org.accessimind.connect`. On Linux use `journalctl --user -u ami-connect.service`. On Windows check the first terminal. Redact private data before sharing logs.

### Replacing or losing a device

1. List paired devices on the server and identify the right one. Replace `DEVICE_ID` below with the device ID from **list**. It differs from the pairing code and the server’s 12-character ID.
2. Revoke only that device and check the list again. If you still have the device, open **AI → AccessiMind Connect** in its panel and use the corresponding **Unpair** button. Unpairing in the panel only removes the profile from the device.
3. If the device is lost, also revoke any OpenAI and custom gateway credentials stored on it through the respective services. Review other accounts and network credentials that may be affected.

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

[Back to setup](setup.md) · [Daily use](user-guide.md)
