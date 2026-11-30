# Shopping list: Electrokit (Sweden)

Everything for Trampa except the ESP32 board can be bought from [Electrokit](https://www.electrokit.com/) in Malmö.
Prices are in SEK including 25 % VAT, checked 30 November 2026. Shipping is from 35 SEK.
Small parts (resistors, diodes, transistors) are sold in tens; the price shown is for what you have to buy.

## Basic build: 2 footswitches, 9 V battery

| Qty | Part | Electrokit | Price |
|---|---|---|---|
| 1 | Hammond 1590B aluminium box | [41003991](https://www.electrokit.com/aluminiumlada-gjuten-1590b-112x60x31mm) | 149 |
| 1 | Stripboard made for the 1590B (Electrokit ProtoPCB EKB21) | [41016706](https://www.electrokit.com/electrokit?page=2) | 42 |
| 1 | Regulator Pololu S7V8F3, 3.3 V step-up/step-down | [41017867](https://www.electrokit.com/switchregulator-2.7-11.8v-/-3.3v-1a) | 120 |
| 1 | Power switch: Pololu Mini Pushbutton Power Switch LV (#2808) | [41017857](https://electrokit.com/en/elektronisk-strombrytare-2.2v-20v-6a) | 69 |
| 1 | Antenna cable U.FL to SMA female | [41013985](https://www.electrokit.com/adapterkabel-sma-u.fl-150mm) | 69 |
| 1 | Antenna 2.4 GHz, 2 dBi, SMA | [link](https://www.electrokit.com/en/antenna-wifi-2.4ghz-2dbi-sma) | 36 |
| 2 | Footswitch, momentary 3PDT (use one pole) | [41017751](https://www.electrokit.com/fotomkopplare-3-pol-on-onlodoron) | 78 |
| 1 | RGB LED 5 mm, diffused, common cathode | [40307103](https://www.electrokit.com/produkt/led-5mm-rgb-diffus-cc) | 6.50 |
| 1 | LED holder 5 mm, metal | [41023963](https://www.electrokit.com/led-tillbehor/) | 9.50 |
| 10 | BAT85 Schottky diode (replaces BAT43) | [40310085](https://www.electrokit.com/bat85-do-35-30v-200ma) | 15 |
| 10 | Resistor 100 kΩ 0.6 W 1 % | [40811510](https://www.electrokit.com/motstand-metallfilm-0.6w-1100kohm-100k) | 10 |
| 10 | Resistor 22 kΩ | [40811422](https://www.electrokit.com/motstand-metallfilm-0.6w-122kohm-22k) | 10 |
| 10 | Resistor 220 Ω | [40811222](https://www.electrokit.com/motstand-metallfilm-0.6w-1220ohm-220r) | 10 |
| 10 | Resistor 47 Ω | [40811147](https://www.electrokit.com/motstand-metallfilm-0.6w-147ohm-47r) | 10 |
| 1 | Capacitor 100 nF ceramic | [41015538](https://www.electrokit.com/kondensatorer) | 2.90 |
| 1 | Capacitor 100 µF 16 V electrolytic | [40520017](https://www.electrokit.com/el.lyt-100uf-16v-85c-5x11mm) | 0.60 |
| 1 | 9 V battery clip, robust | [41015699](https://www.electrokit.com/batterikontakt-9v-rigid-150mm) | 7.50 |
| | **Total** | | **645 SEK** |

The Pololu power switch replaces the self-built power switch board (Q1, Q2, R1, R3, R4). Its wiring is being added to
the guide; until then, see the self-built option below.

Plus the ESP32 board (ESP32-WROOM-32U, 38 pins), which Electrokit doesn't stock, a 9 V battery, wire and heat shrink.

## Changes and extras

| Change | Electrokit | Price |
|---|---|---|
| 4 footswitches instead of 2 (2 more 3PDT) | 41017751 | +78 |
| Li-ion instead of 9 V: USB-C charger TP4056 with protection | [41037030](https://www.electrokit.com/usb-c-laddmodul-extra-skydd-li-ion/lipo-1a) | +85 |
| … and a LiPo cell 3.7 V 2000 mAh (drop the 9 V clip) | [41017312](https://www.electrokit.com/batteri-lipo-3.7v-2000mah) | +169 − 7.50 |
| Self-built power switch board instead of the Pololu switch: 2N7000 (10 pcs) + 1 kΩ (10 pcs), and no Pololu switch | [40327000](https://www.electrokit.com/en/2n7000-to-92-n-ch-60v-200ma), [40811310](https://www.electrokit.com/0.6w-metallfilm-1) | +23.50 − 69 |

The self-built board also needs an **AO3401A** P-channel MOSFET (SOT-23) and a SOT-23 adapter, which Electrokit
doesn't sell – get them from DigiKey, Mouser or AliExpress. With the Pololu switch you can order everything from one shop.

## About the footswitches

The 3PDT switches at Electrokit are the kind used in guitar pedals: cheap and sturdy, but they click and take a lot
of room under the lid. For quiet, short switches get **soft-touch SPST momentary** footswitches (12 mm hole), for
example from [Musikding](https://www.musikding.de/) (about 3.50 € each).

| Build | Cost at Electrokit |
|---|---|
| 2 footswitches, 9 V | about 645 SEK |
| 4 footswitches, 9 V | about 725 SEK |
| 4 footswitches, Li-ion with USB-C charging | about 970 SEK |

Without the ESP32 board and shipping.
