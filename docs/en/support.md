# PED — Troubleshooting and support

[Türkçe](../tr/destek.md) · [Start](../../README.md) · [Setup](setup.md) · [User guide](user-guide.md) · [Assistants](ai.md)

Start with the last step that worked. Change one thing at a time. Most connection issues can be diagnosed without flashing the card again.

## The card starts but the keys seem unresponsive

1. If letters appear on your computer, the card is in Bluetooth keyboard mode. To exit keyboard mode, press and release Ctrl alone three times within three seconds, or hold the top button for two seconds. The card restarts in normal mode.
2. In a menu, press and release H. If you hear “Main menu”, press H again within three seconds. Stop when you hear “Returning to the main menu”. Single press skips the preview.
3. Use **1 → 1** to check the battery. Hearing an item's name is the preview. Use **5 → 4 → 1** to change double press.
4. If speech is silent, raise the volume with +. Enable voice guidance under Settings in the panel if needed. **5 → 4 → 2** toggles the current setting.

## Android shows a connected keyboard but typing produces no text

1. In Android Bluetooth settings, open device settings for **AccessiMind Keys**. Enable **Text input** if available.
2. Tap an empty note. Press and release A once on the card. Double press does not apply to ordinary typing.
3. If typing still fails, forget only **AccessiMind Keys** and [pair the keyboard again](user-guide.md). Compare all six digits when prompted. Cancel if they differ.

## Windows cannot find the card

- Check power and the USB data cable. Open Device Manager. Find the COM port that disappears and returns when you unplug and reconnect the card.
- Close serial monitors and disconnect other ESP32 boards. Avoid Bluetooth COM ports.
- Open PowerShell in the extracted Genel folder. Replace COM7 with your port.

```powershell
.\AccessiMind.exe --verify
.\AccessiMind.exe COM7 --status
```

If the firmware version appears, USB is working. Run `AccessiMind.exe` to configure Wi-Fi. If flashing was interrupted, verify the model and checksum before following the [installation procedure](setup.md#install) again.

## The panel does not open or rejects the code

**Updated firmware only.** With the v0.6.0-dev download, press **9** and use the HTTPS address announced by the card.

1. If <https://accessimind/> is not found, try <https://accessimind.local/>. If both names fail, press **9** for the current IP address. The browser and card should be on the same local network. Guest networks may isolate devices.
2. Open the HTTPS address. Compare the fingerprint over USB. If it differs, stop before entering anything. See [panel access](setup.md#panel).
3. For “Header fields are too long”, try the same address in a private window. Clear old site data for this address only.
4. Use **0** to hear the current panel code. Keep any leading zeros. After five failed attempts wait a minute. Connect uses a separate pairing code.

## The assistant is silent or the wrong provider answers

- Check connectivity with **1 → 2** and the active assistant with **1 → 3**. Try one short question first.
- For Connect, use **4 → 8** to check authorization. A successful result does not test speech. Check the speech and chat services separately on your server.
- Include the city in a location-specific request. Use **W** or **4 → 5** to search. For OpenClaw or Hermes, check the Connect version and the web tool on the server. See [provider troubleshooting](ai.md#help).

## Files appear to be missing

Check internal storage and SD separately. The card can use internal storage without an SD card. A partition left by another firmware may contain files. Avoid formatting it and back up important data first. A file may be listed even if the card cannot play it. See [supported formats](user-guide.md).

## Report a problem

Use the [GitHub issue form](https://github.com/sarperarikan/PED-Personal-Device/issues/new/choose). Include model, version, language, double press setting, keys, expected prompt and actual prompt. If you use a screen reader, include its name, version and where focus stopped. Keep private recordings and screenshots out of the report. See [security and privacy](../../SECURITY.md).
