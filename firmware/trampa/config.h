/*
 * Trampa – ESP32 Bluetooth foot switch (BLE keyboard / BLE MIDI)
 * Copyright (C) 2026 Jon Solberg
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

// Hardware settings. Change these if you wire the pedal differently.
#pragma once

#define FW_VERSION "1.1.0"
#define DEVICE_NAME "Trampa"

// Footswitches (momentary, to GND through a Schottky diode, see hardware/).
// A second diode from each footswitch to the power switch's A pin turns it on.
// GPIO 32/33/25/26 have internal pull-ups and are not boot strapping pins.
static const uint8_t BTN_PINS[4] = {32, 33, 25, 26};
#define MAX_BUTTONS 4

// To the OFF pin of the Pololu Mini Pushbutton Power Switch LV (#2808).
// A short HIGH pulse turns the power off. 100k pull-down on the line.
#define PIN_OFF 27
#define OFF_PULSE_MS 50

// RGB status LED, one resistor per colour.
#define PIN_LED_R 16
#define PIN_LED_G 17
#define PIN_LED_B 18
#define LED_COMMON_ANODE 0   // set to 1 for a common-anode RGB LED

// Battery voltage through a 100k / 22k divider taken after the power switch.
#define PIN_VBAT 34
#define VBAT_DIVIDER ((100.0f + 22.0f) / 22.0f)

// Timing
#define DEBOUNCE_MS 15
#define MODE_SELECT_MS 1200     // hold this long at power-on to choose a mode
#define POWER_OFF_COMBO_MS 3000 // hold buttons 1 + 2 this long to power off
#define CONFIG_IDLE_MIN 15      // config mode turns off after this long without use
#define LOWBAT_OFF_S 30         // turn off after this long below the empty voltage
