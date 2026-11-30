# Trampa – hardware

More detail for building Trampa, in the order you build it. The short version is in the
[build guide in the main README](../README.md#building-trampa), and everything is also in the
[build and user manual (PDF)](../docs/Trampa-manual.pdf).

## What you build

The power runs through a chain of four parts. Only the power switch board is something you build yourself:

**9 V battery → power switch board → regulator → ESP32 board**

- **Battery:** nothing to build – solder the clip on: red to BAT+, black to GND on the power switch board.
- **Power switch board:** you build it on a small piece of stripboard (Q1, Q2, R1, R3–R6, C1).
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
| 2–4 | Momentary footswitch, normally open, soft-touch (12 mm hole) | Not latching! “Soft-touch” ones are quiet and short. |
| 1 | [Pololu S7V8F3](https://www.pololu.com/product/2122), 3.3 V step-up/step-down regulator, 1 A | Works from 2.7 to 11.8 V, so it runs on a 9 V battery and on a Li-ion cell all the way down. Very low idle current. |
| 1 | Q1: AO3401A P-channel MOSFET, SOT-23 | Logic level, Vgs max ±12 V (fine at 9 V). Solder it to a small SOT-23 adapter board. |
| 1 | Q2: 2N7000 N-channel MOSFET, TO-92 | A BS170 works too. |
| 2 per switch | D1–D8: BAT43 Schottky diodes (DO-35) | Two per footswitch. BAT85 or BAT42 also work. Low forward voltage matters here. |
| 3 | 100 kΩ (R1, R4, R5) | |
| 1 | 22 kΩ, 1 % (R6) | Battery divider. |
| 1 | 1 kΩ (R3) | |
| 1 | C1: 100 nF ceramic | Across R6. |
| 1 | C2: 100 µF, 6.3 V or more, electrolytic | From 3.3 V to GND right at the ESP32 board, takes the Wi-Fi / Bluetooth current peaks. |
| 1 | 5 mm RGB LED, common cathode, diffused, + 5 mm LED bezel | One LED with three colours inside (red, green, blue) and four legs. For a common-anode LED set `LED_COMMON_ANODE 1` in `config.h` and connect the common leg to 3.3 V. |
| 1 | 220 Ω (R7) | Series resistor for the RGB LED’s **red** leg. |
| 2 | 47 Ω (R8, R9) | Series resistors for the RGB LED’s **green** and **blue** legs. Change the three to balance the colours or the brightness. |
| 1 | 9 V battery clip and a strap or velcro | 9 V version. |
| – | Small perfboard, thin silicone wire, heat shrink, foam tape | |

Buying in Sweden? There is a ready [Electrokit shopping list with prices](electrokit.md) (about 646 SEK without the ESP32 board).

**Li-ion version instead of 9 V:**

| Qty | Part | Notes |
|---|---|---|
| 1 | TP4056 USB-C charger module **with protection** (DW01 + MOSFETs, pins B+ B− OUT+ OUT−) | OUT+ goes where the 9 V + would go, OUT− to GND. Charges while you play. |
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
| 3V3 | S7V8F3 VOUT, C2 + |
| GND (both sides) | Common ground |
| IO32 / IO33 / IO25 / IO26 | Footswitch 1 / 2 / 3 / 4 through D1 / D3 / D5 / D7 (anode on the ESP32 side) |
| IO27 | R3 → Q2 gate (R4 100 k to GND) – power hold |
| IO34 | Battery divider R5 / R6 |
| IO16 / IO17 / IO18 | LED red / green / blue through R7 / R8 / R9 |

All of these are free on the 38-pin ESP32 board and none of them are boot strapping pins. If your board
labels its pins as D32, P32 or G32, it is the same pin.

## How the power switch works

Q1 sits between the battery and everything else. R1 holds its gate at the battery voltage, so it is
off and the pedal draws only leakage current (well under 1 µA) – no mechanical power switch needed.

Every footswitch is connected to its own ESP32 input through one diode and to the shared **GATE**
net through a second diode. Stepping on any footswitch pulls GATE low, Q1 turns on, the ESP32 starts and
the first thing the firmware does is set IO27 high. Q2 then keeps GATE low after you let go. To switch
off, the firmware sets IO27 low (after you have released all switches, or the press would turn it on
again).

The battery is measured after the switch (R5/R6), so the divider uses no current when the pedal is off.

Because the ESP32 has to boot before it can hold the power on, press the footswitch for about half a
second when switching on. If the ESP32 crashes or browns out, the power simply switches off – press
again to restart.

## Building

1. **Firmware first.** Install it while the ESP32 board is still loose (see [Firmware first](#firmware-first)).
   After that you update over Wi-Fi from the editor, so the USB port never needs to be reachable.
2. Test on the bench: connect the footswitches, LED, regulator and power switch board with the battery, check that a
   press switches on (LED white, then blue), that the battery level blinks, and that holding
   footswitches 1 + 2 for three seconds switches it off. Start it in config mode and watch the
   switches light up in the editor.
3. Drill the box. With three switches, a row along the long side about 28 mm apart works; four
   switches need about 24 mm spacing, which is tight for feet – three is the sweet spot for a 1590B.
   The LED goes above the row, the SMA bulkhead (6.5 mm hole) on the right end, so the antenna stands
   beside the pedal. For the Li-ion version, add a slot for the USB-C charging port.
4. Fit the parts. Space is tight with the 9 V battery: keep the ESP32 board flat (no pin headers), put the
   power switch board on a small piece of stripboard, and insulate everything from the box with tape.
5. Measure the battery voltage with a multimeter and set **Battery calibration** in the editor
   (measured on the multimeter ÷ shown in the editor).

## Battery life

These are estimates, not measurements yet: the ESP32 at 80 MHz with a Bluetooth connection uses
roughly 40–60 mA at 3.3 V. That gives something like 8–15 hours on an alkaline 9 V battery and
30–40 hours on a 2000 mAh Li-ion cell. Turn the LED brightness down to save a little more. Off, it
uses practically nothing.
