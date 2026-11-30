# Trampa – hardware

More detail for building Trampa, in the order you build it. The short version is in the
[build guide in the main README](../README.md#building-trampa), and everything is also in the
[build and user manual (PDF)](../docs/Trampa-manual.pdf).

## What you build

Everything is ready-made – you solder wires and a few small parts, but there is no circuit board to make.
The power runs through a chain of four parts:

**9 V battery → power switch → regulator → ESP32 board**

- **Battery:** solder the clip on: red to VIN, black to GND on the power switch.
- **Power switch:** a ready-made [Pololu Mini Pushbutton Power Switch LV](https://www.pololu.com/product/2808).
  R1 goes from its OFF pin to GND, and the battery divider (R2, R3, C1) sits at its VOUT and GND pins.
- **Regulator:** a ready-made Pololu board – three wires: VIN, GND, VOUT.
- **ESP32 board:** ready-made – install the firmware, then wire it up.

The footswitch diodes go straight onto the switch lugs and the LED resistors onto the LED legs.

## Parts list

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

Buying in Sweden? There is a ready [Electrokit shopping list with prices](electrokit.md).

**Li-ion version instead of 9 V:**

| Qty | Part | Notes |
|---|---|---|
| 1 | TP4056 USB-C charger module **with protection** (DW01 + MOSFETs, pins B+ B− OUT+ OUT−) | OUT+ to VIN on the power switch, OUT− to GND. Charges while you play. |
| 1 | 1S LiPo / Li-ion cell, 1000–2000 mAh | A flat pouch cell (for example 103450, about 34 × 50 × 10 mm) fits the 1590B much better than an 18650. |

In the editor, set **Battery** to *Li-ion* so the battery percentage is right.

## Firmware first

Install the firmware while the ESP32 board is still loose on the desk, over USB – see
[Install the firmware](../README.md#2-install-the-firmware) in the main README.

## Wiring

![Wiring](wiring.svg)

Prefer pictures? Here is the same wiring drawn with the real parts – every wire ends in a label that tells you where it goes:

![Wiring in pictures](wiring-pictorial.svg)

## Pins

| ESP32 | Goes to |
|---|---|
| 3V3 | S7V8F3 VOUT |
| GND (both sides) | Common ground |
| IO32 / IO33 / IO25 / IO26 | Footswitch 1 / 2 / 3 / 4 through D1 / D3 / D5 / D7 (anode on the ESP32 side) |
| IO27 | OFF pin of the power switch (R1 100 k to GND) – power off |
| IO34 | Battery divider R2 / R3 |
| IO16 / IO17 / IO18 | LED red / green / blue through R4 / R5 / R6 |

All of these are free on the 38-pin ESP32 board and none of them are boot strapping pins. If your board
labels its pins as D32, P32 or G32, it is the same pin.

## How the power switch works

The [Pololu Mini Pushbutton Power Switch LV](https://www.pololu.com/product/2808) sits between the battery and
everything else. When it is off it uses about 0.01 µA, so there is no need for a mechanical on/off switch.

Every footswitch is connected to its own ESP32 input through one diode and to the power switch's **A** pin
through a second diode. A to ground is the power switch's "on only" connection: stepping on any footswitch
switches the pedal on, and stepping on one while it is already on does nothing to the power. The power switch then
stays on by itself – the ESP32 doesn't have to hold it, so a short tap is enough.

To switch off, the firmware waits until you have released all footswitches (or the press would switch it straight
back on) and sends a short high pulse from IO27 to the **OFF** pin. R1 keeps OFF low while the ESP32 starts.

The diodes keep the footswitch lines apart and keep the voltage on A away from the ESP32's inputs. Use Schottky
diodes (BAT85, BAT43): their low voltage drop lets a footswitch pull A low enough. If footswitch 1 doesn't switch
the pedal on, solder the A wire straight onto its lug instead of through D2.

The battery is measured after the power switch (R2/R3 from VOUT), so the divider uses no current when the pedal is off.

If the ESP32 should ever hang, the power stays on until the battery is taken out or the power switch's own button
(on the board, inside the box) is pressed.

## Building

1. **Firmware first.** Install it while the ESP32 board is still loose (see [Firmware first](#firmware-first)).
   After that you update over Wi-Fi from the editor, so the USB port never needs to be reachable.
2. Test on the bench: connect the footswitches, LED, regulator and power switch with the battery, check that a
   press switches on (LED white, then blue), that the battery level blinks, and that holding
   footswitches 1 + 2 for three seconds switches it off. Start it in config mode and watch the
   switches light up in the editor.
3. Drill the box. With three switches, a row along the long side about 28 mm apart works; four
   switches need about 24 mm spacing, which is tight for feet – three is the sweet spot for a 1590B.
   The LED goes above the row, the SMA bulkhead (6.5 mm hole) on the right end, so the antenna stands
   beside the pedal. For the Li-ion version, add a slot for the USB-C charging port.
4. Fit the parts. Space is tight with the 9 V battery: keep the ESP32 board flat (no pin headers), fix the
   power switch and the regulator with foam tape, and insulate everything from the box with tape.
5. Don't plug in USB while the battery is in and the pedal is on – both would feed the 3.3 V line.
6. Measure the battery voltage with a multimeter and set **Battery calibration** in the editor
   (measured on the multimeter ÷ shown in the editor).

## Battery life

These are estimates, not measurements yet: the ESP32 at 80 MHz with a Bluetooth connection uses
roughly 40–60 mA at 3.3 V. That gives something like 8–15 hours on an alkaline 9 V battery and
30–40 hours on a 2000 mAh Li-ion cell. Turn the LED brightness down to save a little more. The power switch's own red LED adds about 2 mA on a 9 V
battery (Pololu gives about 210 µA per volt); if you are comfortable with tiny surface-mount
parts you can remove that LED. Off, it
uses practically nothing.
