# PED — Personal Device installation and first connection

PED is a personal device project running AccessiMind OS. You will see or hear the AccessiMind name during setup and on the device.

**0.6.0-dev · General package · M5Stack Cardputer-ADV 8 MB · Windows x64**

[Türkçe kurulum kılavuzu](../tr/kurulum.md) · [User guide](user-guide.md) · [AI setup](ai.md) · [Project home](../../README.md)

For your first installation, have a USB-C data cable and a password-protected 2.4 GHz Wi-Fi network ready. You can finish setup without an SD card or AI account. The general package contains no preconfigured assistant profile.

- **If the card runs other firmware**, [download and verify the package](#package), then [install the firmware](#install).
- **If the card already boots this release**, go to [USB setup](#usb). You can skip flashing.
- **To choose device preferences without a computer**, follow [the spoken wizard](#card).
- **If the card is online**, [open the panel](#panel). For help, see [troubleshooting](#help).

<a id="package"></a>
## 1. Download and verify

1. Open [the PED 0.6.0-dev release on GitHub](https://github.com/sarperarikan/PED-Personal-Device/releases/tag/v0.6.0-dev). Under **Assets**, choose `PED-Personal-Device-0.6.0-dev.zip`. GitHub’s automatic **Source code** archives do not include the ready-to-run Windows installer.
2. Open PowerShell in your Downloads folder. Before running any software from the archive, use the following command.

   ```powershell
   Get-FileHash -Algorithm SHA256 -LiteralPath .\PED-Personal-Device-0.6.0-dev.zip | Select-Object -ExpandProperty Hash
   ```

3. Compare all 64 characters with the published SHA-256 digest for this release. If using a checksum list, find the row with the exact ZIP file name. Letter case does not matter. If the values differ, stop and download the file again from the trusted release page.
4. Select the ZIP in File Explorer. Press **Shift+F10** and choose **Extract All** from the context menu. Extract each release into a separate folder, then open **Genel**. Keep `Kur.cmd`, `AccessiMind.exe`, `SHA256SUMS` and `installer-tools` together. For offline help, open `START.html` in English or `BASLA.html` in Turkish.
5. Optionally open PowerShell in this folder and run the following commands. Neither writes to the card.

   ```powershell
   .\AccessiMind.exe --verify
   .\AccessiMind.exe --check
   ```

   The first command checks six installation files against the bundled checksums and lists detected ESP32 USB ports. The second should report “Genel paket. Profil yok.” This means “General package. No profile.” These standalone checks default to Turkish. Always check the ZIP digest separately. The internal list alone cannot confirm the origin of the archive.

<a id="install"></a>
## 2. First installation or firmware update

**Risk of data loss.** Back up important files and obtain what you need to restore your original firmware before continuing. The installer writes the bootloader, partition table, startup data and application. It does not erase the entire flash. A compatible partition layout may retain previous network and assistant settings. Never assume your data will survive a change of layout. Installing the general package does not remove personal data from the card or perform a factory reset.

1. Check the product label or purchase record for **M5Stack Cardputer-ADV 8 MB**. The USB identifier, ESP32-S3 chip and flash size alone cannot confirm the model.
2. Disconnect other ESP32 boards. Close serial monitors and earlier setup windows. Turn the card on and connect it directly to your computer with a USB-C data cable. Keep it connected throughout installation.
3. Select `Kur.cmd` in the extracted folder and press **Enter**. In the Windows console, type each answer and press **Enter** to submit. Double press applies only to physical card controls. If you miss a prompt, use your screen reader’s review command to reread the previous line.
4. Type **2** for English or **1** for Turkish. The installer selects the port if it finds one compatible device. If asked for a port, open Windows Device Manager and look under **Ports (COM & LPT)**. Before starting the write, you can identify the port that disappears and returns when you disconnect and reconnect the card. Avoid Bluetooth serial ports.
5. Listen for the version and port. If the model and port are correct, type **YES** in uppercase in English or **EVET** in Turkish, then press Enter. If unsure, submit a blank line to cancel.
6. Wait for both writing and verification to complete. After “Firmware verified. The card is starting.” the card restarts. The Windows tool waits about ten seconds before starting USB setup. You may also hear the card’s spoken wizard. Complete your choices in one place.

**After an update**, the card skips first-time questions when it has saved preferences. The Windows tool may switch to the language stored on the card. To change it permanently, open **8 Language and input** on the card. To review preferences, use **5 Settings → 4 Accessibility → 5 Setup wizard**.

<a id="usb"></a>
## 3. Windows setup and Wi-Fi over USB

This step starts automatically after installation. To return later, run `AccessiMind.exe`, choose your language and enter the card’s COM port. This route does not reflash the firmware.

### First-time preferences

1. At **Double press**, type **1** or press Enter without typing to turn it on. Type **2** to turn it off.
2. At **Voice guidance**, type **1** or press Enter without typing to keep spoken feedback. **2** turns off spoken menus and key announcements.
3. Listen to the review. **1** saves, **2** asks both questions again. On any of these three screens, **0** exits without saving so you can continue on the card. A blank Enter at the review does not save.
4. Wait for “Language and accessibility preferences saved.” If you already saved elsewhere, check the card’s current settings.

### Connect to your network

1. When the card is offline, type **Y** at the English prompt or **E** at the Turkish prompt. A blank Enter skips network setup. If the card is already connected, this question is skipped. You can change networks under **Settings** in the panel.
2. At **2.4 GHz network name**, type the exact network name, including case and spaces. Then enter the password. The Windows tool does not automatically retrieve it from your computer. A new network requires a name of 1–32 bytes and a password of 8–63 bytes. Some characters use multiple bytes.
3. The console hides the password as you type. Work in a private place and check whether your screen reader echoes typed characters.
4. If replacing a saved network that the card cannot join, activate **0** on the card. Type all four spoken digits in Windows, including any leading zeros. The first network setup does not require a panel PIN.
5. Wait for “Wi-Fi connected.” The card saves the credentials after joining the target network and obtaining an IP address. Your computer can stay on its current network. Setup does not start a separate open hotspot.
6. When the console shows the panel address and certificate fingerprint, keep the window open. [Continue to the panel](#panel).

<a id="card"></a>
## 4. Use the card’s spoken wizard

**Default key behavior.** Press and release a key. Listen to the preview, then press the same key again within three seconds of the first press. For example, **5 → 4 → 5** means **5, 5**, then **4, 4**, then **5, 5**. A different key cancels the pending pair. If double press is off, select a number once and press **Enter** to open it. Press direct shortcuts once.

The wizard runs on first boot. To open it again, use **5 → 4 → 5**. The current press rule applies until you save. **Space** repeats the step, **Delete** goes back one step and **H** returns to the main menu without saving the draft. If you leave first setup unfinished, it returns on the next boot.

1. **Language.** Choose **2** for English or **1** for Turkish.
2. **Double press.** Choose **1** for on or **2** for off.
3. **Voice guidance.** Choose **1** for on or **2** for off. The wizard speaks even if menu speech is off.
4. **Connection or assistant.** Follow the choices announced for your current state.
   - Offline, **1** defers setup and **2** starts Bluetooth network setup after saving. Choose **1** to continue over USB.
   - Online without an assistant, **1** defers setup, **2** searches the network, **3** reads the panel PIN and **4** opens remote server selection.
   - With a paired assistant, **1** keeps it and **2** tests the connection. With a configured but unpaired assistant, **1** keeps it and **3** reads the panel PIN.
5. **Review.** Listen for the language, double press, voice guidance and next action. Choose **1** to save. Any selected connection action starts after saving.

**Example.** To start a new offline card in English with double press and speech enabled, listen for each step before moving on. Press **2** twice at the first step, then **1** twice at each of the remaining four steps. Run `AccessiMind.exe` in Windows to configure Wi-Fi later.

<a id="bluetooth"></a>
## 5. Bluetooth network setup

**USB is the simplest Windows option.** The general package does not include a client that writes Wi-Fi credentials over Bluetooth. Pairing in your computer’s Bluetooth settings alone does not send them. Use this option if you have a compatible Bluetooth Low Energy (BLE) client.

1. On the card, choose **5 Settings → 8 Bluetooth network setup**. On the confirmation screen, **Enter** restarts in Bluetooth mode. **Delete** goes back and **H** returns to the main menu. **8 → 4** is the separate Bluetooth keyboard mode for typing.
2. Select **AccessiMind-BT**. Use **1** on the card to hear the six-digit code and enter it in the pairing prompt.
3. Send the network name and password from your trusted client. The card tries the connection and saves the credentials on success. It restarts in normal mode after the operation. **Delete** exits this mode, which stays open for up to four minutes.
4. Check the connection with **9**. If you hear no address, use USB setup.

For client developers, the BLE service is `1cfe2000-6821-4baf-9ea8-4a176addec01` and the read/write characteristic is `1cfe2001-6821-4baf-9ea8-4a176addec01`. Send `ssid` and `password` in a single JSON object over an encrypted, authenticated connection. The message may contain up to 256 bytes. Do not share your Wi-Fi password with an unknown application.

<a id="panel"></a>
## 6. HTTPS management panel and PIN

**Updated firmware only.** With the v0.6.0-dev download, press **9** and use the HTTPS address announced by the card.

1. Connect your phone or computer to the same local network as the card. USB alone does not provide network access. Try <https://accessimind/> if your router resolves DHCP hostnames or Windows can resolve the name via NetBIOS. If the name is unavailable, try <https://accessimind.local/> using mDNS. If neither name resolves, press **9** to hear the IP address and type it after `https://`, or use the full address shown by the Windows USB tool.
2. In the Windows console, **Enter** opens the browser. Type **N** at the English prompt or **H** at the Turkish prompt to exit. To enter the address manually, use **Ctrl+L** to focus the browser address bar.
3. You may see a warning about the local certificate. Find the **SHA-256** fingerprint in the browser’s certificate details. Compare all 64 characters with the value obtained over USB. Ignore case, spaces and separators. If you cannot verify it or the values differ, do not sign in. Read the address and fingerprint again using the USB tool.
4. Find the **Management panel** heading. Use **Tab** and **Shift+Tab** to move between controls. Select the sign-in language under **Panel language**. After sign-in, the card’s saved language takes effect.
5. Activate **0** or **P** on the card to hear your four-digit panel PIN. Type it into **Panel PIN**, including leading zeros. Activate **Sign in**. Do not enter the Bluetooth or assistant pairing code here.
6. Review the card’s status under **Home**. If the panel wizard opens, follow **Language → Keys and speech → Connections → Review**. Navigate with **Next** and **Back**. **Save and finish** applies your preferences. If you selected a connection action, complete it in the form that opens. **Cancel** closes the wizard without saving.
7. [Configure your assistant](ai.md) under **AI**. Use **Lock** when you finish.

The PIN is valid for 15 minutes from the last announcement. Asking again before expiry may repeat the same code. The panel locks 15 minutes after sign-in. Five incorrect attempts invalidate the code. USB and HTTPS share this limit. Wait one minute, then activate **0** to hear a fresh PIN.

<a id="help"></a>
## 7. Troubleshooting

- **Card not detected.** Try another data cable and a direct USB port. Check the COM number again. Close other applications using the serial connection.
- **Checksum mismatch.** Stop installation. Download and verify the release in a separate folder. Avoid mixing files from different versions.
- **Firmware verified but USB setup did not start.** Wait for boot to finish. The port may have changed. Run `AccessiMind.exe` with the new COM number. To read only the version and HTTPS status, replace `COM7` with your port in the following example.

  ```powershell
  .\AccessiMind.exe COM7 --status
  ```

- **A single press only speaks an option name.** Release the key and press it again within three seconds. If you miss the window, repeat both presses.
- **Speech is off.** From the main menu, **5 → 4 → 2** toggles voice guidance. Alternatively, open the spoken wizard with **5 → 4 → 5** and turn speech on.
- **No IP address is spoken.** Allow time for the connection after boot. Check the network, 2.4 GHz support and password. Try USB setup again.
- **Panel does not open.** Use **9** to get the current address. Guest networks may block communication between devices. Wait for voice requests or file transfers to finish. Exit Bluetooth mode. If the browser says “Header fields are too long”, open the same verified address in a new private window.
- **Sign-in fails.** Listen again with **0**. After a reboot or IP change, discard the old PIN. If five attempts failed, wait one minute.
- **If you need more help**, include the firmware version, card model, Windows version, last successful step, exact key sequence and error message. Omit passwords, PINs, network names, IP addresses, API keys, private files and raw diagnostic logs.

Next, [learn to use the card](user-guide.md) or [connect your first assistant](ai.md).
