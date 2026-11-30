/*
 * Trampa – settings: what every button sends, stored as JSON in flash (NVS).
 * Copyright (C) 2026 Jon Solberg – GNU GPL v3 or later, see LICENSE.
 */
#pragma once
#include <Preferences.h>
#include <ArduinoJson.h>

enum Mode : uint8_t { MODE_KEYBOARD = 0, MODE_MIDI = 1, MODE_CONFIG = 2 };

enum ActType : uint8_t {
  A_NONE, A_KEY, A_MEDIA,                 // keyboard mode
  A_CC, A_CCM, A_CCT, A_NOTE, A_NOTET,    // MIDI mode
  A_PC, A_PCUP, A_PCDN,
  A_BAT, A_OFF,                           // both modes
  A_COUNT
};
static const char *ACT_NAMES[A_COUNT] = {
  "none", "key", "media", "cc", "ccm", "cct", "note", "notet",
  "pc", "pc+", "pc-", "bat", "off"
};

struct Action {
  uint8_t t = A_NONE;
  uint8_t ch = 1;      // MIDI channel 1-16
  uint16_t n = 0;      // key usage, consumer usage, CC, note or program
  uint8_t v = 127;     // value / velocity / "on" value
  uint8_t off = 0;     // "off" value for momentary and toggle CC
  uint8_t min = 0;     // program range for pc+ / pc-
  uint8_t max = 127;
  uint8_t m = 0;       // keyboard modifiers (bit 0 Ctrl, 1 Shift, 2 Alt, 3 GUI)
};

struct Settings {
  uint8_t buttons = 3;
  uint16_t longMs = 600;
  uint16_t idleMin = 30;     // 0 = never
  uint16_t noConnMin = 5;    // 0 = never
  uint8_t ledLevel = 40;     // percent
  uint8_t battery = 0;       // 0 = 9 V alkaline, 1 = Li-ion
  float vcal = 1.0f;         // battery voltage calibration factor
  char apPass[33] = "footswitch";
  Action act[2][MAX_BUTTONS][2];   // [mode][button][0 = short, 1 = long]
};

Settings cfg;
Preferences prefs;

static Action mk(uint8_t t, uint16_t n = 0, uint8_t v = 127, uint8_t ch = 1, uint8_t off = 0) {
  Action a; a.t = t; a.n = n; a.v = v; a.ch = ch; a.off = off; return a;
}

// HID usages used by the defaults
#define K_PGUP 0x4B
#define K_PGDN 0x4E
#define K_UP 0x52
#define K_DOWN 0x51
#define K_SPACE 0x2C
#define K_ENTER 0x28

void settingsDefaults(Settings &s) {
  s = Settings();
  Action (&k)[MAX_BUTTONS][2] = s.act[MODE_KEYBOARD];
  k[0][0] = mk(A_KEY, K_PGUP);  k[0][1] = mk(A_KEY, K_UP);
  k[1][0] = mk(A_KEY, K_PGDN);  k[1][1] = mk(A_KEY, K_DOWN);
  k[2][0] = mk(A_KEY, K_SPACE); k[2][1] = mk(A_BAT);
  k[3][0] = mk(A_KEY, K_ENTER); k[3][1] = mk(A_NONE);
  Action (&m)[MAX_BUTTONS][2] = s.act[MODE_MIDI];
  for (int b = 0; b < MAX_BUTTONS; b++) m[b][0] = mk(A_CCT, 80 + b, 127, 1, 0);
  m[0][1] = mk(A_PCDN); m[1][1] = mk(A_PCUP);
  m[2][1] = mk(A_BAT);  m[3][1] = mk(A_NONE);
}

static uint8_t clampU8(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

static void actionFromJson(JsonVariantConst j, Action &a) {
  a = Action();
  const char *t = j["t"] | "none";
  for (uint8_t i = 0; i < A_COUNT; i++) if (!strcmp(t, ACT_NAMES[i])) a.t = i;
  a.ch = clampU8(j["ch"] | 1, 1, 16);
  int nmax = a.t == A_MEDIA ? 0x3FF : (a.t == A_KEY ? 0xE7 : 127);
  int n = j["n"] | 0; a.n = n < 0 ? 0 : (n > nmax ? nmax : n);
  a.v = clampU8(j["v"] | 127, 0, 127);
  a.off = clampU8(j["off"] | 0, 0, 127);
  a.min = clampU8(j["min"] | 0, 0, 127);
  a.max = clampU8(j["max"] | 127, 0, 127);
  if (a.max < a.min) a.max = a.min;
  a.m = (j["m"] | 0) & 0x0F;
}

static void actionToJson(const Action &a, JsonObject j) {
  j["t"] = ACT_NAMES[a.t];
  switch (a.t) {
    case A_KEY: j["n"] = a.n; j["m"] = a.m; break;
    case A_MEDIA: j["n"] = a.n; break;
    case A_CC: j["ch"] = a.ch; j["n"] = a.n; j["v"] = a.v; break;
    case A_CCM: case A_CCT: j["ch"] = a.ch; j["n"] = a.n; j["v"] = a.v; j["off"] = a.off; break;
    case A_NOTE: case A_NOTET: j["ch"] = a.ch; j["n"] = a.n; j["v"] = a.v; break;
    case A_PC: j["ch"] = a.ch; j["n"] = a.n; break;
    case A_PCUP: case A_PCDN: j["ch"] = a.ch; j["min"] = a.min; j["max"] = a.max; break;
    default: break;
  }
}

// Reads a full or partial JSON settings object over the current values.
bool settingsFromJson(const String &json, Settings &s, String &err) {
  JsonDocument d;
  DeserializationError e = deserializeJson(d, json);
  if (e) { err = e.c_str(); return false; }
  if (!d.is<JsonObject>()) { err = "not an object"; return false; }
  s.buttons = clampU8(d["buttons"] | s.buttons, 2, MAX_BUTTONS);
  s.longMs = constrain((int)(d["longMs"] | s.longMs), 200, 3000);
  s.idleMin = constrain((int)(d["idleMin"] | s.idleMin), 0, 600);
  s.noConnMin = constrain((int)(d["noConnMin"] | s.noConnMin), 0, 600);
  s.ledLevel = clampU8(d["ledLevel"] | s.ledLevel, 0, 100);
  const char *bt = d["battery"] | (s.battery ? "liion" : "9v");
  s.battery = !strcmp(bt, "liion") ? 1 : 0;
  s.vcal = constrain((float)(d["vcal"] | s.vcal), 0.8f, 1.2f);
  if (d["apPass"].is<const char *>()) {
    const char *p = d["apPass"];
    size_t l = strlen(p);
    if (l != 0 && (l < 8 || l > 32)) { err = "Wi-Fi password must be 8-32 characters (or empty)"; return false; }
    strlcpy(s.apPass, p, sizeof(s.apPass));
  }
  const char *modes[2] = {"keyboard", "midi"};
  for (int md = 0; md < 2; md++) {
    JsonArrayConst arr = d[modes[md]];
    if (arr.isNull()) continue;
    for (int b = 0; b < MAX_BUTTONS && b < (int)arr.size(); b++) {
      actionFromJson(arr[b]["short"], s.act[md][b][0]);
      actionFromJson(arr[b]["long"], s.act[md][b][1]);
    }
  }
  return true;
}

String settingsToJson(const Settings &s) {
  JsonDocument d;
  d["version"] = 1;
  d["buttons"] = s.buttons;
  d["longMs"] = s.longMs;
  d["idleMin"] = s.idleMin;
  d["noConnMin"] = s.noConnMin;
  d["ledLevel"] = s.ledLevel;
  d["battery"] = s.battery ? "liion" : "9v";
  d["vcal"] = s.vcal;
  d["apPass"] = s.apPass;
  const char *modes[2] = {"keyboard", "midi"};
  for (int md = 0; md < 2; md++) {
    JsonArray arr = d[modes[md]].to<JsonArray>();
    for (int b = 0; b < MAX_BUTTONS; b++) {
      JsonObject o = arr.add<JsonObject>();
      actionToJson(s.act[md][b][0], o["short"].to<JsonObject>());
      actionToJson(s.act[md][b][1], o["long"].to<JsonObject>());
    }
  }
  String out;
  serializeJson(d, out);
  return out;
}

void settingsLoad() {
  settingsDefaults(cfg);
  prefs.begin("trampa", true);
  String j = prefs.getString("cfg", "");
  prefs.end();
  String err;
  if (j.length() && !settingsFromJson(j, cfg, err)) settingsDefaults(cfg);
}

bool settingsSave() {
  String j = settingsToJson(cfg);
  if (j.length() > 3900) return false;   // NVS string limit
  prefs.begin("trampa", false);
  bool ok = prefs.putString("cfg", j) == j.length();
  prefs.end();
  return ok;
}

uint8_t loadLastMode() {
  prefs.begin("trampa", true);
  uint8_t m = prefs.getUChar("mode", MODE_KEYBOARD);
  prefs.end();
  return m > MODE_MIDI ? (uint8_t)MODE_KEYBOARD : m;
}

void saveLastMode(uint8_t m) {
  if (m > MODE_MIDI || m == loadLastMode()) return;
  prefs.begin("trampa", false);
  prefs.putUChar("mode", m);
  prefs.end();
}

bool takeFlag(const char *key) {
  prefs.begin("trampa", false);
  bool f = prefs.getBool(key, false);
  if (f) prefs.remove(key);
  prefs.end();
  return f;
}

void setFlag(const char *key) {
  prefs.begin("trampa", false);
  prefs.putBool(key, true);
  prefs.end();
}
