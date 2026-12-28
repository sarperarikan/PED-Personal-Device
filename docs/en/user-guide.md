# PED — Personal Device user guide

**AccessiMind OS 0.6.0-dev · General package · M5Stack Cardputer-ADV**

[Download the general package](https://github.com/sarperarikan/PED-Personal-Device/releases/tag/v0.6.0-dev) · [Türkçe kullanım kılavuzu](../tr/kullanim.md) · [First-time setup](setup.md) · [AI and pairing](ai.md)

This guide starts after the device boots. On a new device, choose a language and complete the setup wizard first. Key names and menu prompts work offline. An SD card is optional.

## First exercise and navigation

**5 → 4 → 1** means use the keys in sequence. Do not hold them together. Numbers refer to the physical menus. In the web panel, use the named sections and buttons.

- **Double press on** — Press each number twice. The first press announces the option. Release the key and press it again within three seconds to activate it. A different key cancels the pending double press. You can also press a number once and then press Enter twice.
- **Double press off** — Press a number once and then Enter to open it. Direct commands such as H, Delete, volume keys and the top button work with one press.
- **Delete (Del)** goes back one level. When leaving a submenu for the main menu, you hear “Returning to the main menu” followed by your previous selection.
- **H** returns directly to the main menu. With double press on, the first H says “Main menu” and the second says “Returning to the main menu”. In the setup wizard, H discards unsaved choices.
- **+ or =** raises the volume. **−** lowers it. The range is 5% to 100% in steps of five percentage points.

**Try it** — With double press on, press 1 twice. Wait for “Home”. Press 1 twice again. When you hear the battery level, press H twice. This exercise leaves your settings unchanged. Home is the first information screen in the main menu.

## 1. Home and the control panel

Use **1 → 1** for battery level, **1 → 2** for Wi-Fi connection status, **1 → 3** for the active assistant, **1 → 4** for version and memory, and **1 → 5** for the panel address.

**Updated firmware only.** With the v0.6.0-dev download, press **9** and use the HTTPS address announced by the card.

1. On the same local network as the card, open <https://accessimind/>. If the name is unavailable, try <https://accessimind.local/>. If neither name resolves, press **9** to hear the IP address and type it after `https://`. If the panel is off, check Wi-Fi first.
2. Compare the certificate fingerprint over USB as described in the [setup guide](setup.md#panel). If it differs, do not sign in.
3. Press **0** or **P** on the device to hear the four-digit panel code. Enter every digit, including leading zeros. Listen in private.
4. Use **Home** in the panel to check signal strength, uptime and hardware details. The code lasts 15 minutes. After five incorrect attempts, wait one minute and request the code again.

**Voice guidance** at the top of the panel controls browser speech. **Settings → Audio and accessibility → Voice guidance on the device** controls the speaker on the device. If you use a screen reader, you can leave browser speech off to avoid overlapping voices.

## 2. File manager

**2 → 1** opens internal storage and **2 → 2** opens the SD card. Each page holds up to six entries. The first entry is selected. Use **1–6** to select and open an item on the current page. **7** moves back one page and **8** moves forward. Delete goes to the parent folder. If a long list does not fit, organize files into smaller folders.

### Copy a file from your computer

1. Create a plain text file. For example, save `Hello` in `note.txt`.
2. In the panel, choose **Files → Internal storage**. Optionally enter `Notes` under **New folder name**, select **Create folder** and open it.
3. Choose the file under **Upload a file to the selected folder**. Select **Upload file**. The limit is **64 KiB** per file. If the name already exists, use a new name.
4. Select **Read** next to the file to check its contents. On the device, open the same folder and file via **2 → 1**. Leave and reopen a folder to refresh its contents.

### Formats and limits

- The device opens short text files up to **4 KiB**. The screen shows an excerpt. The spoken preview spells a limited number of Latin letters and digits from the beginning. Use the panel and your screen reader to read the full text.
- The device plays **8–48 kHz, 16-bit PCM, mono or stereo WAV** files. You can also choose **Play on device** next to the file in the panel.
- Use **Preview and download** for images, audio and videos supported by your browser. For PDFs, office documents and archives, choose **Prepare download**, follow the download link containing the file name, then open the file in a suitable app on your computer or phone.
- **Delete** is permanent. Download a backup and check the path in the confirmation dialog. You can only delete empty folders.

**If internal storage will not open**, protect your existing files. Use **Initialize internal storage** only for a new, blank data partition. The firmware refuses to initialize a nonempty partition. This operation is separate from installing firmware and formatting an SD card. Never format to recover missing files.

## 3. Apps

### 3 → 1 · Infrared remotes

The device transmits NEC commands. It has no receiver to learn buttons from an existing remote.

1. Look up the NEC address and command in the target device's manual. Open **Applications** in the panel.
2. Enter a distinct button name such as `Living room TV volume down`. Names can use up to 40 bytes. Enter the address (0–65535) and command (0–255) as decimal numbers.
3. Choose **Save button**. Reusing a name updates that entry. You can store up to 16 functions.
4. Point the transmitter at the target. Open the entry via **3 → 1** or use **List saved buttons** and **Send** in the panel. “Sent” confirms transmission. Check the target's response separately. You can edit or delete the entry in the panel.

### 3 → 2 · Lua apps

1. Upload the included `merhaba.lua` to the root of **Internal storage** in the panel. Select **Read** and review its source.
2. On the device, select and open the file via **3 → 2**. When prompted to run it, confirm with Enter. Press Enter twice if double press is enabled.
3. The sample prints `AccessiMind OS` and a total of `15`. For a script on an SD card or in a subfolder, find it in **Files** and confirm **Run**.

Scripts do not start automatically. Only run code you trust. The limits are 8 KiB of source, 32 KiB of memory, 1 KiB of output and 50,000 instructions. Both `print` and `say` produce text output. Scripts have no direct access to the network, file system, module loading or device credentials.

### 3 → 3 · Cloud access

The device directs you to the panel. This version imports from **FTPS** servers using explicit TLS. Plain FTP, SFTP and Google Drive connections are unavailable.

1. In **Applications → Cloud files**, enter the server domain without a protocol, port (default 21), username and a remote directory starting with `/`.
2. Enter the password last. Select **List remote directory**. After selecting a subdirectory, enter the password again and list it.
3. For **Import location**, choose internal storage or SD card. Re-enter the password and select **Import** next to the file. The limit is 8 KiB. Find the imported file in the root of your chosen storage location. The password is not saved.

## 4. AI

**4 → 1** selects OpenAI, **4 → 2** OpenClaw and **4 → 3** Hermes. Configure the profile first. **4 → 6** or **Space** finds a local assistant. **4 → 7** opens remote pairing. **4 → 8** tests the connection.

Use **4 → 4** or the top button to start recording. Speak, then press the top button or Enter to send. Delete cancels. Double press also applies while recording. Use **W** or **4 → 5** to request a web search. Direct OpenAI search works as before. For OpenClaw or Hermes, pair the device with an up-to-date AccessiMind Connect server and enable a web tool for the assistant on that server. The panel may disconnect briefly during a voice request. [Configure and test AI providers](ai.md)

## 5. Settings

- **5 → 1** searches for assistants on your network. **5 → 2** announces the volume. **5 → 3** opens the Bluetooth keyboard confirmation screen.
- **5 → 4 → 1** toggles double press, **5 → 4 → 2** voice guidance, **5 → 4 → 3** detailed announcements and **5 → 4 → 4** high contrast. **5 → 4 → 5** reopens the setup wizard.
- **5 → 5** and **5 → 6** are shortcuts for detailed announcements and high contrast. **5 → 7** stops network sharing. **5 → 8** asks you to confirm Wi-Fi setup over Bluetooth.

**Restore double press** — With single press enabled, start at the main menu and press 5, Enter, 4, Enter, 1, Enter. If the device is silent, open **Settings → Audio and accessibility** in the panel, check the volume, enable **Voice guidance on the device** and choose **Save preferences**.

**Change Wi-Fi** — In **Settings → Wi-Fi connection**, enter a 2.4 GHz network name and password, then select **Save network**. For the same network, leave the password blank to keep it. If you switch networks, press 9 to hear the new address.

**Share your connection** — With the device connected to Wi-Fi, open **Settings → Network sharing**. Create a unique password of 12–63 printable ASCII characters without spaces. Select **Start sharing**. Connect trusted devices to `AccessiMind-Router`. The panel may disconnect briefly as IPv4 sharing starts. When finished, use **Stop sharing** or **5 → 7** on the device.

## 6. Guide

Listen to the built-in instructions using **6 → 1** for navigation, **6 → 2** for the panel, **6 → 3** for the voice assistant and **6 → 4** for the keyboard and remote.

## 7. About

**7 → 1** announces version information. **7 → 2** plays a privacy reminder. Settings stored on the device are unencrypted in this version. Remove stored credentials before giving the device to anyone else. Keep passwords, codes, network details and API keys out of support requests.

## 8. Language and input

**8 → 1** selects Turkish and **8 → 2** selects English. **8 → 3** toggles Turkish Q Shift shortcuts. In the panel, use **Language and input** and select **Save language and input**.

### Use the Bluetooth keyboard

1. Open Bluetooth settings on your Windows, Android, iOS or Linux device. On the Cardputer, select **8 → 4** or **5 → 3**. At this point H returns to the main menu and Delete goes back. Confirming with Enter restarts the device in keyboard mode.
2. Select **AccessiMind Keys**. The keyboard announces when it is ready. If the phone shows six digits, compare them with the spoken digits. Only if all six match, press **Enter** on the keyboard and select **Pair** on the phone. Otherwise press **Delete** and cancel on the phone. Press Enter or Delete twice if double press is enabled. If the phone shows an input field, enter the six digits spoken for that attempt on the phone. Do not reuse a previous code. If pairing is still pending, the code repeats once after twelve seconds. Before connecting, double-press **1** or the top button to hear the status or current code again. Press once if double press is off. Once connected, **1** types normally. Pairing failure and disconnection have distinct announcements. On the connected device, set the physical keyboard layout to **Turkish Q** for Turkish or **English (US)** for English.
3. In a blank text field, press each key once. H types a letter. The management panel is unavailable in this mode.
4. To exit keyboard mode, press and release Ctrl alone three times within three seconds, or hold the top button for two seconds. The device restarts in normal mode.

### Turkish Q characters

With Turkish shortcuts on and Caps Lock off, hold the modifiers and press the letter once.

| Key | Alone | Shift | Fn | Fn + Shift |
|---|---|---|---|---|
| I | ı | i | I | İ |
| U | u | ü | U | Ü |
| O | o | ö | O | Ö |
| G | g | ğ | G | Ğ |
| S | s | ş | S | Ş |
| C | c | ç | C | Ç |

For example, to type **gül**, press G, then Shift + U, then L. Turning shortcuts off restores standard Shift capitalization.
