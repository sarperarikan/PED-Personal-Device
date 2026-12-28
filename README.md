# PED — Personal Device

[English](README.md) · [Türkçe kullanım ve kurulum](README.tr.md) · [Release notes and downloads](https://github.com/sarperarikan/PED-Personal-Device/releases/tag/v0.6.0-dev)

**A talking, keyboard-operated personal device for M5Stack Cardputer-ADV**  
AccessiMind OS 0.6.0-dev · English and Turkish · Development preview

Check the battery, read a note, send a saved infrared command or use the card as a Bluetooth keyboard without starting a computer. Connect to a network to ask your own assistant a question by voice. Spoken menus and first-run preferences work without an AI account.

**[Download the general package for Windows x64 (ZIP)](https://github.com/sarperarikan/PED-Personal-Device/releases/download/v0.6.0-dev/PED-Personal-Device-0.6.0-dev.zip)** · [Get the SHA-256 checksum](https://github.com/sarperarikan/PED-Personal-Device/releases/download/v0.6.0-dev/SHA256SUMS)

Built for **M5Stack Cardputer-ADV, ESP32-S3, 8 MB** only. Check the model label before installing. Other ESP32-S3 boards may share the USB identifier. PED is the project name. The firmware and Windows utility identify themselves as **AccessiMind**. This repository distributes the general package and its documentation.

**Unreleased panel update** · Open the panel at <https://accessimind/> or <https://accessimind.local/> on the same network. If neither name resolves, press **9** for the IP address. Verify the new certificate fingerprint over USB. The v0.6.0-dev download still uses the IP address.

**Unreleased keyboard update** · [Pairing and typing](docs/en/user-guide.md) now cover spoken confirmation and the Ctrl shortcut. The v0.6.0-dev download predates these changes.

**Unreleased web search fix** · [W with OpenClaw or Hermes](docs/en/ai.md) requires updated firmware, Connect and a compatible gateway. The linked v0.6.0-dev download predates this change.

## Start here

- **Installing for the first time?** Follow [Download, verification and setup](docs/en/setup.md). Back up your files first. Flashing replaces the existing firmware.
- **Already running PED?** Explore [all eight menus and practical examples](docs/en/user-guide.md).
- **Bringing your own assistant?** Compare [OpenAI, OpenClaw, Hermes and AccessiMind Connect](docs/en/ai.md). No account, personal server profile or API key is preconfigured.
- **Something did not work?** Start with [Troubleshooting by symptom](docs/en/support.md). Read [Security and data handling](SECURITY.md) before sharing any information.

## Your first five minutes

1. Connect the card to a Windows PC with a USB-C data cable. Verify and extract the entire ZIP. Open **START.html** in the **Genel** folder to read the English guide offline.
2. Run `Kur.cmd` to flash the card. Confirm only after checking the hardware and port. If the firmware is already installed, run `AccessiMind.exe` to resume setup without flashing.
3. Choose **2** for English or **1** for Turkish. Keep voice guidance and double press enabled for the first exercise. Enter the name and password of your 2.4 GHz Wi-Fi network when prompted.
4. At the main menu, press **1** twice. After hearing “Home”, press **1** twice again to hear the battery level. Press **H** twice to hear “Returning to the main menu”.
5. Once connected, use **9** to hear the panel address. Open that HTTPS address on the same network. Compare the certificate fingerprint with the one reported over USB. Use **0** to hear the four-digit panel code and enter it in the browser.

**Double press** means pressing and releasing the same key twice within three seconds. On the card, 8 → 2 means 8, 8, 2, 2. Type normally on the PC. With double press disabled, select a number on the card and press Enter to open it.

## Quick reference

| Task | Keys on the card |
| --- | --- |
| Back one level or return to the main menu | Delete or H |
| Change language | 8 → 2 English, 8 → 1 Turkish |
| Toggle double press | 5 → 4 → 1 |
| Toggle voice guidance | 5 → 4 → 2 |
| Run the setup wizard again | 5 → 4 → 5 |
| Start the Bluetooth keyboard | 8 → 4, then Enter to confirm restart |
| Leave the Bluetooth keyboard | Press and release Ctrl alone three times in three seconds, or hold the top button for two seconds |
| Find a local assistant | Space |
| Record and send a question | Use the top button to start, then use it again to send |

## Preview limits

An SD card is optional. The infrared transmitter needs known NEC codes. Bluetooth keyboard mode runs separately. Keep the management panel on a trusted local network. Credentials on the card are stored without encryption in this preview. Network, speech and AI services may have their own charges and data policies.

[Release scope and testing notes](CHANGELOG.md) · [Report a problem](https://github.com/sarperarikan/PED-Personal-Device/issues/new/choose)
