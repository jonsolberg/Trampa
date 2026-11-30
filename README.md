# Trampa

**An ESP32 Bluetooth foot switch with two to four buttons in a Hammond 1590B.** It works as a
Bluetooth keyboard – a page turner for tabs and scores, a foot switch for apps like Side B, media keys –
or as a Bluetooth MIDI controller sending CC, notes and program changes. Every footswitch has a short
and a long press, and you set them all up in a web editor that the pedal serves itself.

*Trampa* is Swedish for “to step on (a pedal)”.

- **Keyboard mode** – Bluetooth LE keyboard (HID): any key with Ctrl / Shift / Alt / Cmd, Page Up / Down,
  arrows, F1–F24, media keys. Shows up as *Trampa Keys*.
- **MIDI mode** – Bluetooth LE MIDI: CC, CC momentary, CC toggle, notes (held or toggled), program
  change, program up / down. Shows up as *Trampa MIDI*.
- **Config mode** – the pedal starts its own Wi-Fi and serves the editor at http://192.168.4.1. Works in
  any browser (Firefox too), on a phone or a computer. Firmware updates go the same way.
- **Soft-latch power** – no power switch: step on any footswitch to switch on, and it switches itself fully
  off after a time you choose. Battery level on the LED and over Bluetooth (phones show it next to the
  keyboard).
- **9 V battery** or a **Li-ion cell with USB-C charging**.

![Wiring](hardware/wiring.svg)

## Using it

| To | Do this | LED |
|---|---|---|
| Switch on | Step on any footswitch for about half a second | White, then the mode’s colour and the battery level |
| Keyboard mode | Hold footswitch **1** while switching on, until the LED changes | Blue |
| MIDI mode | Hold footswitch **2** while switching on | Magenta |
| Config mode | Hold footswitches **1 + 2** while switching on | Cyan, breathing |
| Same mode as last time | Just a short press | |
| Switch off | Hold footswitches **1 + 2** for three seconds, a footswitch set to *Switch off*, or wait for the idle timer | Red fade |

The LED blinks while waiting for a connection and stays on when connected. After switching on it shows
the battery: 3 green blinks = over half full, 2 yellow = 20–50 %, 1 red = under 20 %. A red flash every
ten seconds means the battery is almost empty; when it is empty the pedal switches off to protect it.

**Short and long press.** A footswitch without a long-press action sends straight away and holds while
you hold it (keys repeat, notes sustain). With a long-press action, the short action is sent when you let
go, and the long one once you have held it for the long-press time (600 ms by default).

**Pairing.** Pair *Trampa Keys* in the Bluetooth settings like any keyboard. *Trampa MIDI* is connected
from the music app (or Audio MIDI Setup on a Mac, or a BLE MIDI connect app on Android). The two modes
use different Bluetooth addresses, so a phone keeps them apart.

**Side B.** Start Trampa in keyboard mode, open the foot switch settings in Side B and step on the switch
when it asks. Any key works.

## The editor

Start the pedal in config mode, join the Wi-Fi **Trampa-xxxx** (default password `footswitch`, change it
in the editor) and open **http://192.168.4.1** – many phones open it by themselves. There you can:

- choose what each footswitch sends on a short and a long press, in keyboard and MIDI mode,
- use quick set-ups (page turner with Page Up / Down or arrows, media keys, CC toggles, notes, programs),
- set the number of footswitches, long-press time, auto power-off, LED brightness and battery type,
- watch the footswitches light up when you step on them (handy to test the wiring),
- export and import settings as a file, forget Bluetooth pairings and update the firmware.

The same editor is online at **https://jonsolberg.github.io/trampa/** – open it without a pedal to plan a
set-up and export it to a file, then import it on the pedal.

## Building the firmware

1. Install the **Arduino IDE** and the **esp32** boards by Espressif (version 3.x) from the Boards
   Manager.
2. Install the libraries **NimBLE-Arduino** (by h2zero, version 2.x) and **ArduinoJson** (by Benoit
   Blanchon, version 7.x) from the Library Manager.
3. Open `firmware/trampa/trampa.ino`. Choose the board **ESP32 Dev Module** and
   **Tools → Partition Scheme → Minimal SPIFFS (1.9MB APP with OTA)**.
4. Connect the devkit with USB and upload. Do this before the board is built into the box.

Later updates: **Sketch → Export Compiled Binary**, start the pedal in config mode and upload
`trampa.ino.bin` under *Firmware update* in the editor. The pedal switches off when it is done; step on
a footswitch to start the new version.

If you change the editor (`editor/index.html`), run `python3 tools/build_editor.py` to pack it into
`firmware/trampa/editor_html.h` and copy it to `docs/`.

Pins, timing and the device name are in `firmware/trampa/config.h`.

## Hardware

Parts list, how the power switch works and build notes: [hardware/README.md](hardware/README.md).

## Credits

Trampa uses **[NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)** by h2zero for Bluetooth and
**[ArduinoJson](https://arduinojson.org)** by Benoit Blanchon for the settings. Thank you both.

## Support

Trampa is free, open source and has no ads. If you find it useful, you can
[support me on Ko-fi](https://ko-fi.com/jonsolberg) ❤️

[![Support me on Ko-fi](https://img.shields.io/badge/Ko--fi-support%20me-FF5E5B?logo=ko-fi&logoColor=white)](https://ko-fi.com/jonsolberg)

## License

Copyright © 2026 Jon Solberg

This program is free software: you can redistribute it and/or modify it under the terms of the
GNU General Public License as published by the Free Software Foundation, either version 3 of the
License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without
even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
[GNU General Public License](LICENSE) for more details.
