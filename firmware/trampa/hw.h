/*
 * Trampa – status LED, battery measurement and power switch (Pololu #2808).
 * Copyright (C) 2026 Jon Solberg – GNU GPL v3 or later, see LICENSE.
 */
#pragma once
#include "driver/rtc_io.h"

// ---------------------------------------------------------------- LED

struct RGB { uint8_t r, g, b; };
static const RGB C_OFF = {0, 0, 0}, C_WHITE = {255, 255, 255}, C_RED = {255, 0, 0},
                 C_GREEN = {0, 255, 0}, C_YELLOW = {255, 140, 0}, C_BLUE = {0, 70, 255},
                 C_MAGENTA = {255, 0, 180}, C_CYAN = {0, 220, 200};

enum LedPattern : uint8_t { LED_SOLID, LED_BLINK, LED_BREATHE };

struct {
  RGB color = C_OFF;
  LedPattern pattern = LED_SOLID;
  RGB flashColor = C_WHITE;
  uint32_t flashUntil = 0;
  uint32_t lowBatNext = 0;
} led;

static void ledRaw(RGB c, uint8_t levelPct) {
  uint8_t pins[3] = {PIN_LED_R, PIN_LED_G, PIN_LED_B};
  uint8_t v[3] = {c.r, c.g, c.b};
  for (int i = 0; i < 3; i++) {
    uint32_t d = (uint32_t)v[i] * levelPct / 100;
    d = d * d / 255;   // rough gamma so low levels look right
    ledcWrite(pins[i], LED_COMMON_ANODE ? 255 - d : d);
  }
}

void ledBegin() {
  ledcAttach(PIN_LED_R, 5000, 8);
  ledcAttach(PIN_LED_G, 5000, 8);
  ledcAttach(PIN_LED_B, 5000, 8);
  ledRaw(C_OFF, 0);
}

static uint8_t ledLevelMin(uint8_t lvl) { return lvl < 15 ? 15 : lvl; }  // feedback stays visible

void ledSet(RGB c, LedPattern p) { led.color = c; led.pattern = p; }
void ledFlash(RGB c, uint16_t ms = 60) { led.flashColor = c; led.flashUntil = millis() + ms; }

void ledBlink(RGB c, int times, uint16_t on = 180, uint16_t off = 180) {
  for (int i = 0; i < times; i++) {
    ledRaw(c, ledLevelMin(cfg.ledLevel)); delay(on);
    ledRaw(C_OFF, 0); delay(off);
  }
}

// Call often from loop(). Connected = steady colour, waiting = blink / breathe.
void ledUpdate() {
  uint32_t now = millis();
  if (now < led.flashUntil) { ledRaw(led.flashColor, ledLevelMin(cfg.ledLevel)); return; }
  uint8_t lvl = cfg.ledLevel;
  switch (led.pattern) {
    case LED_SOLID: ledRaw(led.color, lvl); break;
    case LED_BLINK: ledRaw((now % 1500) < 120 ? led.color : C_OFF, ledLevelMin(lvl)); break;
    case LED_BREATHE: {
      uint32_t ph = now % 2000;
      uint32_t tri = ph < 1000 ? ph : 2000 - ph;
      ledRaw(led.color, (uint32_t)ledLevelMin(lvl) * tri / 1000);
      break;
    }
  }
}

// ---------------------------------------------------------------- battery

float vbatNow = 0;
uint8_t vbatPct = 100;
bool vbatPresent = false;
uint32_t lowSince = 0;

static const float CURVE_9V[][2] = {{9.3, 100}, {8.9, 80}, {8.4, 60}, {7.9, 40}, {7.4, 20}, {6.9, 5}, {6.5, 0}};
static const float CURVE_LI[][2] = {{4.15, 100}, {4.0, 85}, {3.87, 65}, {3.77, 45}, {3.7, 25}, {3.62, 10}, {3.45, 0}};

static uint8_t curvePct(const float (*c)[2], int n, float v) {
  if (v >= c[0][0]) return 100;
  for (int i = 1; i < n; i++)
    if (v >= c[i][0]) return c[i][1] + (v - c[i][0]) * (c[i - 1][1] - c[i][1]) / (c[i - 1][0] - c[i][0]);
  return 0;
}

float batteryEmptyVolts() { return cfg.battery ? 3.40f : 6.4f; }

void batteryRead() {
  uint32_t mv = 0;
  for (int i = 0; i < 16; i++) mv += analogReadMilliVolts(PIN_VBAT);
  float v = mv / 16.0f / 1000.0f * VBAT_DIVIDER * cfg.vcal;
  vbatNow = vbatNow == 0 ? v : vbatNow * 0.8f + v * 0.2f;   // smooth
  vbatPresent = vbatNow > 1.5f;   // nothing on the divider = powered from USB
  vbatPct = !vbatPresent ? 100 : (cfg.battery ? curvePct(CURVE_LI, 7, vbatNow) : curvePct(CURVE_9V, 7, vbatNow));
}

RGB batteryColor() { return vbatPct > 50 ? C_GREEN : (vbatPct > 20 ? C_YELLOW : C_RED); }

// 3 green blinks = over 50 %, 2 yellow = 20-50 %, 1 red = under 20 %.
void showBattery() {
  int n = vbatPct > 50 ? 3 : (vbatPct > 20 ? 2 : 1);
  ledRaw(C_OFF, 0); delay(250);
  ledBlink(batteryColor(), n, 220, 220);
  delay(150);
}

// ---------------------------------------------------------------- power

bool btnRaw(uint8_t i) { return digitalRead(BTN_PINS[i]) == LOW; }
bool anyBtnRaw() { for (int i = 0; i < MAX_BUTTONS; i++) if (btnRaw(i)) return true; return false; }

// The power switch latches by itself; just keep its OFF line low.
void powerInit() {
  pinMode(PIN_OFF, OUTPUT);
  digitalWrite(PIN_OFF, LOW);
}

// Turns the pedal fully off. If we are still alive afterwards we run from USB,
// so sleep and wake on footswitch 1 instead.
void powerOff() {
  for (int i = 100; i >= 0; i -= 4) { ledRaw(C_RED, (uint32_t)ledLevelMin(cfg.ledLevel) * i / 100); delay(20); }
  ledRaw(C_OFF, 0);
  uint32_t t = millis();
  while (anyBtnRaw() && millis() - t < 8000) delay(10);   // the press would switch us on again
  delay(50);
  digitalWrite(PIN_OFF, HIGH);    // pulse the power switch's OFF pin
  delay(OFF_PULSE_MS);
  digitalWrite(PIN_OFF, LOW);
  delay(800);
  // Still running: USB power.
  rtc_gpio_pullup_en((gpio_num_t)BTN_PINS[0]);
  rtc_gpio_pulldown_dis((gpio_num_t)BTN_PINS[0]);
  esp_sleep_enable_ext0_wakeup((gpio_num_t)BTN_PINS[0], 0);
  esp_deep_sleep_start();
}

// Turns off after LOWBAT_OFF_S below the empty voltage (protects the battery).
void batteryGuard() {
  if (!vbatPresent || vbatNow >= batteryEmptyVolts()) { lowSince = 0; return; }
  if (!lowSince) lowSince = millis();
  if (millis() - lowSince > LOWBAT_OFF_S * 1000UL) powerOff();
}

// Short red double blink every 10 s when the battery is low.
void lowBatteryWarning() {
  if (!vbatPresent || vbatPct > 10) return;
  uint32_t now = millis();
  if (now < led.lowBatNext) return;
  led.lowBatNext = now + 10000;
  ledFlash(C_RED, 150);
}
