# Shopping list: Electrokit (Sweden)

Everything for Trampa except the ESP32 board can be bought from [Electrokit](https://www.electrokit.com/) in Malmö.
Prices are in SEK including 25 % VAT, checked 30 November 2026. Shipping is from 35 SEK.
Small parts (resistors, diodes) are sold in tens; the price shown is for what you have to buy.

## Basic build: 2 footswitches, 9 V battery

| Qty | Part | Electrokit | Price |
|---|---|---|---|
| 1 | Hammond 1590B aluminium box | [41003991](https://www.electrokit.com/aluminiumlada-gjuten-1590b-112x60x31mm) | 149 |
| 1 | Regulator Pololu S7V8F3, 3.3 V step-up/step-down | [41017867](https://www.electrokit.com/switchregulator-2.7-11.8v-/-3.3v-1a) | 120 |
| 1 | Power switch: Pololu Mini Pushbutton Power Switch LV (#2808) | [41017857](https://electrokit.com/en/elektronisk-strombrytare-2.2v-20v-6a) | 69 |
| 1 | Antenna cable U.FL to SMA female | [41013985](https://www.electrokit.com/adapterkabel-sma-u.fl-150mm) | 69 |
| 1 | Antenna 2.4 GHz, 2 dBi, SMA | [41032995](https://www.electrokit.com/en/antenna-wifi-2.4ghz-2dbi-sma) | 37 |
| 2 | Footswitch, momentary 3PDT (use one pole) | [41017751](https://www.electrokit.com/fotomkopplare-3-pol-on-onlodoron) | 78 |
| 1 | RGB LED 5 mm, diffused, common cathode | [40307103](https://www.electrokit.com/produkt/led-5mm-rgb-diffus-cc) | 6.50 |
| 1 | LED holder 5 mm, metal (8 mm hole) | [41023965](https://www.electrokit.com/led-hallare-5mm-metall-panelmontage-1) | 19.50 |
| 10 | BAT85 Schottky diode (replaces BAT43) | [40310085](https://www.electrokit.com/bat85-do-35-30v-200ma) | 15 |
| 10 | Resistor 100 kΩ 0.6 W 1 % | [40811510](https://www.electrokit.com/motstand-metallfilm-0.6w-1100kohm-100k) | 10 |
| 10 | Resistor 22 kΩ | [40811422](https://www.electrokit.com/motstand-metallfilm-0.6w-122kohm-22k) | 10 |
| 10 | Resistor 220 Ω | [40811222](https://www.electrokit.com/motstand-metallfilm-0.6w-1220ohm-220r) | 10 |
| 10 | Resistor 47 Ω | [40811147](https://www.electrokit.com/motstand-metallfilm-0.6w-147ohm-47r) | 10 |
| 1 | Capacitor 100 nF ceramic | [41015538](https://www.electrokit.com/kondensatorer) | 2.90 |
| 1 | Capacitor 100 µF 16 V electrolytic | [40520017](https://www.electrokit.com/el.lyt-100uf-16v-85c-5x11mm) | 0.60 |
| 1 | 9 V battery clip, robust | [41015699](https://www.electrokit.com/batterikontakt-9v-rigid-150mm) | 7.50 |
| | **Total** | | **614 SEK** |

Plus the ESP32 board (ESP32-WROOM-32U, 38 pins), which Electrokit doesn't stock, a 9 V battery, wire and heat shrink.

On 30 November the BAT85 diodes were out of stock until about 11 December; BAT43 or BAT42 work just as well.

## Changes and extras

| Change | Electrokit | Price |
|---|---|---|
| 4 footswitches instead of 2 (2 more 3PDT) | 41017751 | +78 |
| Li-ion instead of 9 V: USB-C charger TP4056 with protection | [41037030](https://www.electrokit.com/usb-c-laddmodul-extra-skydd-li-ion/lipo-1a) | +85 |
| … and a LiPo cell 3.7 V 2000 mAh (drop the 9 V clip) | [41017312](https://www.electrokit.com/batteri-lipo-3.7v-2000mah) | +169 − 7.50 |

## About the footswitches

The 3PDT switches at Electrokit are the kind used in guitar pedals: cheap and sturdy, but they click and take a lot
of room under the lid. They have nine lugs in three rows. Use one lug in the middle row and the outer lug next to it
that only connects to it while the switch is pressed – check with a multimeter (beep mode) before you solder. That
pair is the footswitch in the wiring diagram; leave the other seven lugs free. For quiet, short switches get **soft-touch SPST momentary** footswitches (12 mm hole).
Guitar-pedal parts shops sell them for a few euros each.

| Build | Cost at Electrokit |
|---|---|
| 2 footswitches, 9 V | about 614 SEK |
| 4 footswitches, 9 V | about 692 SEK |
| 4 footswitches, Li-ion with USB-C charging | about 940 SEK |

Without the ESP32 board and shipping.
