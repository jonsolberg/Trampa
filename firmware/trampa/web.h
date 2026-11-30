/*
 * Trampa – configuration mode: Wi-Fi access point with the web editor,
 * a small JSON API and firmware update over the air.
 * Copyright (C) 2026 Jon Solberg – GNU GPL v3 or later, see LICENSE.
 */
#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Update.h>
#include "editor_html.h"

WebServer web(80);
DNSServer dns;
uint32_t webLastUse = 0;
bool updateDone = false;
String apName;

static void cors() {
  web.sendHeader("Access-Control-Allow-Origin", "*");
  web.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  web.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  web.sendHeader("Cache-Control", "no-store");
  webLastUse = millis();
}

static void sendJson(int code, const String &body) { cors(); web.send(code, "application/json", body); }

static String stateJson() {
  JsonDocument d;
  d["fw"] = FW_VERSION;
  d["name"] = apName;
  JsonArray b = d["pressed"].to<JsonArray>();
  for (int i = 0; i < MAX_BUTTONS; i++) b.add(btnRaw(i) ? 1 : 0);
  d["vbat"] = roundf(vbatNow * 100) / 100;
  d["battery"] = vbatPresent ? vbatPct : -1;
  d["lastMode"] = loadLastMode() == MODE_MIDI ? "midi" : "keyboard";
  String s; serializeJson(d, s); return s;
}

void webBegin() {
  uint8_t mac[6];
  esp_read_mac(mac, ESP_MAC_WIFI_SOFTAP);
  char ssid[24];
  snprintf(ssid, sizeof(ssid), DEVICE_NAME "-%02X%02X", mac[4], mac[5]);
  apName = ssid;
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, strlen(cfg.apPass) >= 8 ? cfg.apPass : nullptr);
  delay(100);
  dns.start(53, "*", WiFi.softAPIP());   // captive portal: any name leads here
  MDNS.begin("trampa");

  web.on("/", HTTP_GET, []() {
    cors();
    web.sendHeader("Content-Encoding", "gzip");
    web.send_P(200, "text/html", (PGM_P)EDITOR_HTML_GZ, EDITOR_HTML_GZ_LEN);
  });
  web.on("/api/config", HTTP_GET, []() { sendJson(200, settingsToJson(cfg)); });
  web.on("/api/config", HTTP_POST, []() {
    Settings s = cfg;
    String err;
    if (!settingsFromJson(web.arg("plain"), s, err)) { sendJson(400, "{\"ok\":false,\"error\":\"" + err + "\"}"); return; }
    cfg = s;
    bool ok = settingsSave();
    sendJson(ok ? 200 : 500, ok ? settingsToJson(cfg) : "{\"ok\":false,\"error\":\"could not save\"}");
    ledFlash(C_GREEN, 300);
  });
  web.on("/api/defaults", HTTP_POST, []() {
    settingsDefaults(cfg);
    settingsSave();
    sendJson(200, settingsToJson(cfg));
  });
  web.on("/api/state", HTTP_GET, []() { sendJson(200, stateJson()); });
  web.on("/api/unpair", HTTP_POST, []() {
    setFlag("unpair");
    sendJson(200, "{\"ok\":true}");
  });
  web.on("/api/off", HTTP_POST, []() {
    sendJson(200, "{\"ok\":true}");
    delay(300);
    powerOff();
  });
  web.on("/api/update", HTTP_POST, []() {
    bool ok = !Update.hasError();
    web.sendHeader("Connection", "close");
    sendJson(ok ? 200 : 500, ok ? "{\"ok\":true}" : String("{\"ok\":false,\"error\":\"") + Update.errorString() + "\"}");
    if (ok) updateDone = true;
  }, []() {
    HTTPUpload &up = web.upload();
    webLastUse = millis();
    if (up.status == UPLOAD_FILE_START) {
      ledSet(C_YELLOW, LED_BREATHE);
      Update.begin(UPDATE_SIZE_UNKNOWN);
    } else if (up.status == UPLOAD_FILE_WRITE) {
      if (Update.write(up.buf, up.currentSize) != up.currentSize) Update.abort();
    } else if (up.status == UPLOAD_FILE_END) {
      Update.end(true);
    } else if (up.status == UPLOAD_FILE_ABORTED) {
      Update.abort();
    }
  });
  web.onNotFound([]() {
    if (web.method() == HTTP_OPTIONS) { cors(); web.send(204); return; }
    cors();
    web.sendHeader("Location", "http://192.168.4.1/");
    web.send(302, "text/plain", "");
  });
  web.begin();
  webLastUse = millis();
}

void webLoop() {
  dns.processNextRequest();
  web.handleClient();
  if (updateDone) {   // new firmware starts the next time the pedal is switched on
    delay(500);
    powerOff();
  }
}
