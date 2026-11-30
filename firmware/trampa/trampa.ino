/*
 * Trampa – ESP32 Bluetooth foot switch
 *
 *   Keyboard mode: a Bluetooth LE keyboard (page turner, Side B foot switch, media keys)
 *   MIDI mode:     Bluetooth LE MIDI (CC, notes, program changes)
 *   Config mode:   Wi-Fi access point with a web editor at http://192.168.4.1
 *
 * Power on by pressing any footswitch (about half a second). To choose a mode,
 * keep holding at power-on until the LED changes colour:
 *   footswitch 1 = keyboard (blue), 2 = MIDI (magenta), 1 + 2 = config (cyan).
 * A short press starts the mode you used last.
 * Power off: hold footswitches 1 + 2 for three seconds, or let it time out.
 *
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
 *
 * Libraries: NimBLE-Arduino 2.x (h2zero), ArduinoJson 7 (Benoit Blanchon).
 * Board: "ESP32 Dev Module", Partition scheme "Minimal SPIFFS (1.9MB APP with OTA)".
 */

#include "config.h"
#include "settings.h"
#include "hw.h"
#include "ble.h"
#include "web.h"

uint8_t mode = MODE_KEYBOARD;
uint32_t lastActivity = 0, lastConnected = 0, lastBatteryRead = 0;

struct Button {
  bool raw = false, down = false;
  uint32_t changedAt = 0, downAt = 0;
  bool longFired = false, immediate = false, suppressed = false;
} btn[MAX_BUTTONS];

bool toggleState[2][MAX_BUTTONS][2];
uint8_t pcCurrent[16];

RGB modeColor() { return mode == MODE_MIDI ? C_MAGENTA : (mode == MODE_CONFIG ? C_CYAN : C_BLUE); }

// ---------------------------------------------------------------- actions

enum Edge { DOWN, UP };

void runAction(uint8_t b, uint8_t which, Edge e) {
  if (mode > MODE_MIDI) return;
  const Action &a = cfg.act[mode][b][which];
  bool &tog = toggleState[mode][b][which];
  uint8_t &pc = pcCurrent[(a.ch - 1) & 0x0F];
  switch (a.t) {
    case A_KEY:   if (e == DOWN) kbPress(a.n, a.m); else kbRelease(a.n, a.m); break;
    case A_MEDIA: mediaSend(e == DOWN ? a.n : 0); break;
    case A_CC:    if (e == DOWN) midiCC(a.ch, a.n, a.v); break;
    case A_CCM:   midiCC(a.ch, a.n, e == DOWN ? a.v : a.off); break;
    case A_CCT:   if (e == DOWN) { tog = !tog; midiCC(a.ch, a.n, tog ? a.v : a.off); } break;
    case A_NOTE:  if (e == DOWN) midiNoteOn(a.ch, a.n, a.v); else midiNoteOff(a.ch, a.n); break;
    case A_NOTET:
      if (e == DOWN) { tog = !tog; if (tog) midiNoteOn(a.ch, a.n, a.v); else midiNoteOff(a.ch, a.n); }
      break;
    case A_PC:    if (e == DOWN) { pc = a.n; midiPC(a.ch, pc); } break;
    case A_PCUP:
      if (e == DOWN) { pc = (pc == 255 || pc >= a.max || pc < a.min) ? a.min : pc + 1; midiPC(a.ch, pc); }
      break;
    case A_PCDN:
      if (e == DOWN) { pc = (pc == 255 || pc <= a.min || pc > a.max) ? a.max : pc - 1; midiPC(a.ch, pc); }
      break;
    case A_BAT:   if (e == DOWN) { batteryRead(); showBattery(); } break;
    case A_OFF:   if (e == DOWN) powerOff(); break;
    default: break;
  }
}

// A tap (short press with a long-press action also set) is sent on release.
void tap(uint8_t b, uint8_t which) {
  runAction(b, which, DOWN);
  delay(12);
  runAction(b, which, UP);
}

bool hasAction(uint8_t b, uint8_t which) { return mode <= MODE_MIDI && cfg.act[mode][b][which].t != A_NONE; }

// ---------------------------------------------------------------- buttons

void onPress(uint8_t b) {
  Button &s = btn[b];
  lastActivity = millis();
  s.downAt = lastActivity;
  s.longFired = false;
  s.suppressed = false;
  ledFlash(C_WHITE);
  // Without a long-press action the short action is sent at once and held
  // for as long as the footswitch is held (keys repeat, notes sustain).
  s.immediate = !hasAction(b, 1);
  if (s.immediate) runAction(b, 0, DOWN);
}

void onRelease(uint8_t b) {
  Button &s = btn[b];
  lastActivity = millis();
  if (s.immediate) runAction(b, 0, UP);
  else if (s.longFired) runAction(b, 1, UP);
  else if (!s.suppressed) tap(b, 0);
}

void pollButtons() {
  uint32_t now = millis();
  for (int b = 0; b < cfg.buttons; b++) {
    Button &s = btn[b];
    bool r = btnRaw(b);
    if (r != s.raw) { s.raw = r; s.changedAt = now; }
    if (s.raw != s.down && now - s.changedAt >= DEBOUNCE_MS) {
      s.down = s.raw;
      if (s.down) onPress(b); else onRelease(b);
    }
    if (s.down && !s.immediate && !s.longFired && !s.suppressed && now - s.downAt >= cfg.longMs) {
      s.longFired = true;
      ledFlash(modeColor(), 150);
      runAction(b, 1, DOWN);
    }
  }
  // Footswitches 1 + 2 together: no tap actions, power off after three seconds.
  if (btn[0].down && btn[1].down) {
    if (!btn[0].longFired) btn[0].suppressed = true;
    if (!btn[1].longFired) btn[1].suppressed = true;
    if (now - max(btn[0].downAt, btn[1].downAt) >= POWER_OFF_COMBO_MS) {
      for (int b = 0; b < MAX_BUTTONS; b++)   // let go of held keys / notes first
        if (btn[b].down && btn[b].immediate) runAction(b, 0, UP);
      powerOff();
    }
  }
}

// ---------------------------------------------------------------- start-up

uint8_t chooseMode() {
  uint8_t last = loadLastMode();
  if (!anyBtnRaw()) return last;          // e.g. powered from USB
  uint32_t t0 = millis();
  ledRaw(C_WHITE, ledLevelMin(cfg.ledLevel));
  while (millis() - t0 < MODE_SELECT_MS) {
    if (!anyBtnRaw()) { delay(DEBOUNCE_MS); if (!anyBtnRaw()) return last; }
    delay(5);
  }
  bool b1 = btnRaw(0), b2 = btnRaw(1);
  if (b1 && b2) return MODE_CONFIG;
  if (b2) return MODE_MIDI;
  if (b1) return MODE_KEYBOARD;
  return last;
}

void setup() {
  powerHold();                       // first thing: keep the power switch on
  setCpuFrequencyMhz(80);
  for (int i = 0; i < MAX_BUTTONS; i++) pinMode(BTN_PINS[i], INPUT_PULLUP);
  analogSetPinAttenuation(PIN_VBAT, ADC_11db);
  settingsLoad();
  ledBegin();
  batteryRead();
  memset(pcCurrent, 255, sizeof(pcCurrent));

  mode = chooseMode();
  saveLastMode(mode);
  ledRaw(modeColor(), ledLevelMin(cfg.ledLevel));
  uint32_t t = millis();
  while (anyBtnRaw() && millis() - t < 10000) delay(10);  // the power-on press sends nothing
  delay(DEBOUNCE_MS * 2);
  showBattery();

  if (mode == MODE_KEYBOARD) bleKeyboardBegin();
  else if (mode == MODE_MIDI) bleMidiBegin();
  else webBegin();

  ledSet(modeColor(), mode == MODE_CONFIG ? LED_BREATHE : LED_BLINK);
  lastActivity = lastConnected = millis();
}

// ---------------------------------------------------------------- main loop

void loop() {
  uint32_t now = millis();
  pollButtons();

  if (now - lastBatteryRead > 2000) {
    lastBatteryRead = now;
    batteryRead();
    batteryGuard();
    lowBatteryWarning();
    if (mode != MODE_CONFIG) bleBatteryUpdate();
  }

  if (mode == MODE_CONFIG) {
    webLoop();
    if (now - max(webLastUse, lastActivity) > CONFIG_IDLE_MIN * 60000UL) powerOff();
  } else {
    if (bleConnected) lastConnected = now;
    ledSet(modeColor(), bleConnected ? LED_SOLID : LED_BLINK);
    if (cfg.idleMin && now - lastActivity > cfg.idleMin * 60000UL) powerOff();
    if (cfg.noConnMin && !bleConnected && now - lastConnected > cfg.noConnMin * 60000UL) powerOff();
  }

  ledUpdate();
  delay(2);
}
