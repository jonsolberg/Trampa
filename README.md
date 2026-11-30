# Trampa

<p align="center"><img src="images/trampa-3d.jpg" alt="Trampa – a blue two-button foot switch in a Hammond 1590B with a glowing multicolour LED and an external antenna (rendering)" width="720"></p>
<p align="center"><sub>A two-button Trampa (rendering)</sub></p>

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
- **No on/off switch** – step on any footswitch to switch on, and it switches itself fully off after a time
  you choose. Battery level on the LED and over Bluetooth (phones show it next to the
  keyboard).
- **9 V battery** or a **Li-ion cell with USB-C charging**.

**Contents:** [Building Trampa](#building-trampa) · [Using it](#using-it) · [The editor](#the-editor) ·
[Updating the firmware](#updating-the-firmware) · [For developers](#for-developers) · [Credits](#credits) ·
[Support](#support) · [License](#license)

## Building Trampa

The [build and user manual (PDF)](docs/Trampa-manual.pdf) has all of this on A4, with an actual-size drilling template,
the first installation, pairing with phones, tablets and computers, and every setting in the editor. More about the
power switch and battery life is in [hardware/README.md](hardware/README.md).

### 1. What you build

Everything is ready-made – you solder wires and a few small parts, but there is no circuit board to make.
The power runs through a chain of four parts:

**9 V battery → power switch → regulator → ESP32 board**

| Part | What you do |
|---|---|
| 9 V battery (or Li-ion cell with charger) | Solder the clip: red to VIN, black to GND on the power switch |
| Power switch ([Pololu Mini Pushbutton Power Switch LV](https://www.pololu.com/product/2808)) | Ready-made. It switches everything on when you step on a footswitch, and the firmware switches it fully off again. Add a 100 kΩ resistor from OFF to GND and the battery divider (two resistors and a capacitor) at its pins |
| Regulator ([Pololu S7V8F3](https://www.pololu.com/product/2122)) | Ready-made – three wires: VIN from VOUT on the power switch, GND, VOUT to 3V3 on the ESP32 board |
| ESP32 board | Ready-made – install the firmware, then wire the footswitches, LED and power to it |

The footswitches each get two small diodes soldered straight onto their lugs, and the LED gets its three
resistors soldered onto its legs.

#### Parts list

| Qty | Part | Notes |
|---|---|---|
| 1 | ESP32 board: ESP32-WROOM-32U devkit, 38 pins, CP2102, micro-USB | The **U** module has no antenna of its own – it needs the pigtail and antenna below. Get one without soldered pin headers if you can, it saves height. |
| 1 | U.FL (IPEX) to SMA female bulkhead pigtail, 10–15 cm | The aluminium box blocks radio, so the antenna must sit outside. |
| 1 | 2.4 GHz antenna with SMA male, short stub type | Same kind as on the ESPHome Bluetooth proxies. |
| 1 | [Hammond 1590B](https://www.hammfg.com/part/1590B) (about 112 × 60 × 31 mm) | |
| 2–4 | Momentary footswitch, normally open, soft-touch (12 mm hole) | Not latching! “Soft-touch” ones are quiet and short. A momentary 3PDT guitar-pedal switch works too: use a middle lug and the outer lug that only connects to it while pressed. |
| 1 | [Pololu S7V8F3](https://www.pololu.com/product/2122), 3.3 V step-up/step-down regulator, 1 A | Works from 2.7 to 11.8 V, so it runs on a 9 V battery and on a Li-ion cell all the way down. Very low idle current. |
| 1 | [Pololu Mini Pushbutton Power Switch LV](https://www.pololu.com/product/2808) (#2808) | Switches the battery on and off. Works from 2.2 to 16 V and uses about 0.01 µA when off. |
| 2 per switch | D1–D8: BAT85 Schottky diodes (DO-35) | Two per footswitch. BAT43 or BAT42 also work. Low forward voltage matters here. |
| 2 | 100 kΩ (R1, R2) | R1 from OFF to GND on the power switch, R2 in the battery divider. |
| 1 | 22 kΩ, 1 % (R3) | Battery divider. |
| 1 | C1: 100 nF ceramic | Across R3. |
| 1 | C2: 100 µF, 6.3 V or more, electrolytic | Straight across the regulator's GND and VOUT pins (stripe, −, on GND). Takes the Wi-Fi / Bluetooth current peaks. |
| 1 | 5 mm RGB LED, common cathode, diffused, + 5 mm LED bezel | One LED with three colours inside (red, green, blue) and four legs. For a common-anode LED set `LED_COMMON_ANODE 1` in `config.h` and connect the common leg to 3.3 V. |
| 1 | 220 Ω (R4) | Series resistor for the RGB LED’s **red** leg. |
| 2 | 47 Ω (R5, R6) | Series resistors for the RGB LED’s **green** and **blue** legs. Change the three to balance the colours or the brightness. |
| 1 | 9 V battery clip and a strap or velcro | 9 V version. |
| – | Thin silicone wire, heat shrink, foam tape | |

Buying in Sweden? There is a ready [Electrokit shopping list with prices](hardware/electrokit.md) (about 614 SEK without the ESP32 board).

**Li-ion version instead of 9 V:**

| Qty | Part | Notes |
|---|---|---|
| 1 | TP4056 USB-C charger module **with protection** (DW01 + MOSFETs, pins B+ B− OUT+ OUT−) | OUT+ to VIN on the power switch, OUT− to GND. Charges while you play. |
| 1 | 1S LiPo / Li-ion cell, 1000–2000 mAh | A flat pouch cell (for example 103450, about 34 × 50 × 10 mm) fits the 1590B much better than an 18650. |

### 2. Install the firmware

Do this first, over USB, before the ESP32 board goes into the box and with nothing else connected to it.
You only do it once – later versions go over Wi-Fi (see [Updating the firmware](#updating-the-firmware)).

**You need:** the ESP32 board, a micro-USB cable that carries data (not a charge-only cable) and a
computer. There are two ways; the first needs no [Arduino IDE](https://www.arduino.cc/en/software).

#### Way 1: the ready-made firmware file (easiest)

1. **Download** [`trampa-1.1.0-full.bin`](https://github.com/jonsolberg/trampa/raw/main/firmware/bin/trampa-1.1.0-full.bin).
2. **Install Python** from [python.org](https://www.python.org/downloads/) if you don't have it (on Windows,
   tick *Add python.exe to PATH* in the installer). Then open a terminal (Windows: *Terminal* or
   *Command Prompt*) and install Espressif's flashing tool, [esptool](https://github.com/espressif/esptool):
   ```
   py -m pip install esptool          (Windows)
   python3 -m pip install esptool     (Mac / Linux)
   ```
3. **Connect the ESP32 board with USB and find its port.**
   - *Windows:* open *Device Manager → Ports (COM & LPT)*. The board shows up as
     **Silicon Labs CP210x USB to UART Bridge (COM5)** – the number differs. If nothing appears, install
     the [CP210x Universal Windows Driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers?tab=downloads)
     from Silicon Labs (*Downloads* tab, for Windows 10 and 11), unzip it, right-click `silabser.inf` → *Install*,
     and plug the board in again.
   - *Mac:* the port is `/dev/cu.usbserial-…` or `/dev/cu.SLAB_USBtoUART` (`ls /dev/cu.*` lists them).
   - *Linux:* usually `/dev/ttyUSB0`.
4. **Flash it.** In the terminal, go to the folder with the file and run (with your own port):
   ```
   py -m esptool --chip esp32 --port COM5 --baud 460800 write-flash 0x0 trampa-1.1.0-full.bin
   ```
   On Mac / Linux use `python3 -m esptool` and the port from step 3. It takes about 30 seconds and ends with
   *Hash of data verified* and *Hard resetting*.
5. **If it stops at `Connecting....`** and then fails: run the command again and, while it says
   *Connecting*, hold the ESP32 board's **BOOT** button (next to the USB port) until the writing starts.

#### Way 2: the Arduino IDE (if you want to build or change the code)

1. Install the **[Arduino IDE](https://www.arduino.cc/en/software)** and, under *Tools → Board → Boards Manager*, the **[esp32](https://github.com/espressif/arduino-esp32)** boards by Espressif
   (version 3.x).
2. Under *Tools → Manage Libraries*, install **[NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)** (by h2zero, version 2.x) and **[ArduinoJson](https://arduinojson.org)**
   (by Benoit Blanchon, version 7.x).
3. Download this repository (*Code → Download ZIP* at the top of this page), unpack it and open `firmware/trampa/trampa.ino`.
4. Choose **Tools → Board → esp32 → ESP32 Dev Module**, **Tools → Partition Scheme → Minimal SPIFFS (1.9MB APP
   with OTA)** and, under *Tools → Port*, the CP210x port from step 3 above.
5. Click **Upload** (the arrow). If it stops at *Connecting…*, hold **BOOT** as in step 5 above.

#### Did it work?

Unplug the USB cable and plug it in again. On a phone, open the Bluetooth settings: **Trampa Keys** shows up
in the list (the pedal starts in keyboard mode the first time). It switches itself off again after five
minutes without a connection. Now go on with the wiring.

### 3. Wiring

<img src="hardware/wiring.svg" alt="Wiring: 9 V battery through the Pololu power switch and the S7V8F3 regulator to the ESP32's 3V3; four footswitches each with two BAT85 diodes to their GPIO and the power switch's A pin; OFF pin on IO27; RGB LED on IO16–18; battery divider on IO34" width="900">

**Prefer pictures?** Here is the same wiring drawn with the real parts. Every wire ends in a label that
tells you where it goes, so you can simply follow along:

<img src="hardware/wiring-pictorial.svg" alt="Pictorial wiring in four panels: the footswitches, LED and antenna socket inside the box, the power switch, the battery and regulator, and the ESP32 board with a label on every wire" width="900">

Stepping on any footswitch pulls the power switch's A pin low and switches the pedal on, and the power switch
stays on by itself. To switch off, the firmware sends a short pulse from IO27 to the power switch's OFF pin.

#### Which ESP32 pin does what

| ESP32 pin | Connected to |
|---|---|
| IO32, IO33, IO25, IO26 | Footswitches 1–4, each through its own BAT85 diode (band towards the switch) |
| IO27 | OFF pin of the power switch (R1 100 kΩ to GND) |
| IO34 | Battery voltage from the R2 / R3 divider |
| IO16, IO17, IO18 | RGB LED red / green / blue through R4 / R5 / R6 |
| 3V3, GND | Regulator output, common ground |

### 4. Drilling

<img src="hardware/drilling.svg" alt="Drilling templates for a 1590B: three 12 mm switch holes 28 mm apart (or four 24 mm apart) on a line 36–38 mm from the back, an 8 mm LED hole in the middle 15 mm from the back, a 6.5 mm SMA hole on the right end and a USB-C slot on the left end" width="700">

Print page 9 of the manual for an actual-size template, and check the hole sizes against your own parts. Lay all the
parts in the box before you drill: the footswitch bodies take most of the depth under the switch row.

### 5. Putting it together

1. **Firmware.** Make sure the ESP32 board has its firmware ([step 2](#2-install-the-firmware)) – it is much easier before it goes in the box.
2. **Drill.** Tape on the template, centre-punch, drill pilot holes and open them with a step bit: 12 mm for the
   switches, 8 mm for the LED bezel, 6.5 mm for the SMA bulkhead. File the USB-C slot for the Li-ion version. Deburr.
3. **Mount** the footswitches, the LED bezel and the SMA bulkhead.
4. **Power switch.** Solder R1 (100 kΩ) between the OFF and GND pins of the Pololu power switch. Leave B, ON and
   CTRL unconnected.
5. **Footswitches.** One lug of every switch to GND. On the other lug, two BAT85 diodes with their bands at the switch:
   one to the switch's GPIO, one to the power switch's A pin.
6. **Regulator.** The power switch's VOUT to the S7V8F3's VIN, the S7V8F3's VOUT to the ESP32 board's 3V3, GND to
   ground. Solder C2 straight across the regulator's GND and VOUT pins, stripe (−) on GND.
7. **Battery divider and OFF line.** At the power switch: R2 (100 kΩ) from VOUT to a wire that goes to IO34, and R3
   (22 kΩ) and C1 (100 nF) from that point to GND. Cover them with heat shrink. A wire from IO27 to OFF.
8. **LED.** Common leg to GND; red through 220 Ω to IO16, green through 47 Ω to IO17, blue through 47 Ω to IO18.
9. **Battery.** 9 V clip red to the power switch's VIN, black to its GND. Li-ion: the cell to the charger's B+/B−,
   OUT+ to VIN, OUT− to GND.
10. **Antenna.** Press the U.FL plug straight onto the module and route the pigtail away from the regulator.
11. **Insulate and fix** with tape under the ESP32 board and on the back of the switches, foam tape for the power
    switch, the regulator and the battery.

### 6. Before you power it up

- Check with a multimeter that there is no short between the battery + and GND, or between 3V3 and GND.
- Battery in, nothing pressed: VOUT on the power switch should be 0 V and its red LED off.
- Step on a footswitch: the power switch's red LED and 3V3 come on and stay on when you let go. Hold footswitches 1 + 2 for three seconds:
  the LED fades red and everything switches off.
- If a footswitch lights up in the editor but doesn't switch the pedal on, check that the diode bands face the switch.
  If footswitch 1 still won't switch it on, solder the A wire straight onto its lug instead of through D2.

**USB and battery:** don't plug in USB while the battery is in and the pedal is on – both would feed the 3.3 V
line. Update over Wi-Fi instead; the USB port doesn't need to be reachable once the pedal is built.

Then start it in config mode and step on each footswitch – it lights up in the editor, which tests the wiring.

## Using it

| To | Do this | LED |
|---|---|---|
| Switch on | Step on any footswitch | White, then the mode’s colour and the battery level |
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

## Updating the firmware

New versions are installed over Wi-Fi – no cable, no Arduino IDE.

1. Download the newest `trampa-x.y.z-update.bin` from [`firmware/bin`](firmware/bin) (or, if you build
   it yourself, use *Sketch → Export Compiled Binary* in the Arduino IDE and take `trampa.ino.bin`).
2. Start the pedal in config mode (hold footswitches 1 + 2 while switching on, the LED turns cyan), join
   the Wi-Fi **Trampa-xxxx** and open **http://192.168.4.1**.
3. Under *Firmware update*, choose the file and press **Update firmware**. The pedal switches off when it is
   done; step on a footswitch to start the new version. Your settings are kept.

Use the **-update.bin** file for this, not the -full.bin file.

## For developers

If you change the editor (`editor/index.html`), run `python3 tools/build_editor.py` to pack it into
`firmware/trampa/editor_html.h` and copy it to `docs/`. Pins, timing and the device name are in
`firmware/trampa/config.h`.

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
