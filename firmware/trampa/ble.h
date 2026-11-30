/*
 * Trampa – Bluetooth LE keyboard (HID over GATT) and Bluetooth LE MIDI.
 * Copyright (C) 2026 Jon Solberg – GNU GPL v3 or later, see LICENSE.
 */
#pragma once
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>
#include "esp_mac.h"

NimBLEServer *bleServer = nullptr;
NimBLEHIDDevice *hid = nullptr;
NimBLECharacteristic *kbInput = nullptr, *mediaInput = nullptr, *midiChar = nullptr, *battChar = nullptr;
volatile bool bleConnected = false;

class ServerCB : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer *s, NimBLEConnInfo &ci) override {
    bleConnected = true;
    // 15-30 ms interval, some slave latency to save power, 4 s timeout
    s->updateConnParams(ci.getConnHandle(), 12, 24, 4, 400);
  }
  void onDisconnect(NimBLEServer *s, NimBLEConnInfo &ci, int reason) override {
    bleConnected = s->getConnectedCount() > 0;
  }
};

// Keyboard (report 1, with LED output report) + consumer control (report 2).
static const uint8_t HID_REPORT_MAP[] = {
  0x05, 0x01, 0x09, 0x06, 0xA1, 0x01, 0x85, 0x01,
  0x05, 0x07, 0x19, 0xE0, 0x29, 0xE7, 0x15, 0x00, 0x25, 0x01, 0x75, 0x01, 0x95, 0x08, 0x81, 0x02,
  0x95, 0x01, 0x75, 0x08, 0x81, 0x01,
  0x95, 0x05, 0x75, 0x01, 0x05, 0x08, 0x19, 0x01, 0x29, 0x05, 0x91, 0x02,
  0x95, 0x01, 0x75, 0x03, 0x91, 0x01,
  0x95, 0x06, 0x75, 0x08, 0x15, 0x00, 0x26, 0xE7, 0x00, 0x05, 0x07, 0x19, 0x00, 0x29, 0xE7, 0x81, 0x00,
  0xC0,
  0x05, 0x0C, 0x09, 0x01, 0xA1, 0x01, 0x85, 0x02,
  0x15, 0x00, 0x26, 0xFF, 0x03, 0x19, 0x00, 0x2A, 0xFF, 0x03, 0x75, 0x10, 0x95, 0x01, 0x81, 0x00,
  0xC0
};

static const char *MIDI_SERVICE = "03B80E5A-EDE8-4B33-A751-6CE34EC4C700";
static const char *MIDI_CHAR = "7772E5DB-3868-4112-A1A9-F2669D106BF3";

static void bleInitCommon(const char *name, bool ownAddress) {
  NimBLEDevice::init(name);
  if (ownAddress) {
    // MIDI mode uses its own (static random) address, so phones and computers
    // see two separate devices and keep their cached services apart.
    uint8_t mac[6], a[6];
    esp_read_mac(mac, ESP_MAC_BT);
    for (int i = 0; i < 6; i++) a[i] = mac[5 - i];
    a[0] ^= 0x5A;
    a[5] |= 0xC0;
    NimBLEDevice::setOwnAddr(a);
    NimBLEDevice::setOwnAddrType(BLE_OWN_ADDR_RANDOM);
  }
  if (takeFlag("unpair")) NimBLEDevice::deleteAllBonds();
  NimBLEDevice::setSecurityAuth(true, false, true);
  NimBLEDevice::setSecurityIOCap(BLE_HS_IO_NO_INPUT_OUTPUT);
  bleServer = NimBLEDevice::createServer();
  bleServer->setCallbacks(new ServerCB());
  bleServer->advertiseOnDisconnect(true);
}

static void bleAdvertise(const NimBLEUUID &uuid, uint16_t appearance, const char *name) {
  NimBLEAdvertising *adv = NimBLEDevice::getAdvertising();
  NimBLEAdvertisementData ad, sr;
  ad.setFlags(BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP);
  ad.setAppearance(appearance);
  ad.addServiceUUID(uuid);
  sr.setName(name);
  adv->setAdvertisementData(ad);
  adv->setScanResponseData(sr);
  adv->enableScanResponse(true);
  adv->start();
}

// ---------------------------------------------------------------- keyboard

struct HeldKey { uint8_t key, mods; };
HeldKey held[6];
uint8_t heldCount = 0;

void bleKeyboardBegin() {
  bleInitCommon(DEVICE_NAME " Keys", false);
  hid = new NimBLEHIDDevice(bleServer);
  kbInput = hid->getInputReport(1);
  hid->getOutputReport(1);   // keyboard LEDs, ignored
  mediaInput = hid->getInputReport(2);
  hid->setManufacturer("Jon Solberg");
  hid->setPnp(0x02, 0x1209, 0x0001, 0x0100);   // pid.codes open-source test ID
  hid->setHidInfo(0x00, 0x01);
  hid->setReportMap((uint8_t *)HID_REPORT_MAP, sizeof(HID_REPORT_MAP));
  hid->setBatteryLevel(vbatPct);
  bleAdvertise(hid->getHidService()->getUUID(), 0x03C1, DEVICE_NAME " Keys");
}

static void kbSend() {
  if (!bleConnected) return;
  uint8_t r[8] = {0};
  for (int i = 0; i < heldCount; i++) { r[0] |= held[i].mods; r[2 + i] = held[i].key; }
  kbInput->setValue(r, 8);
  kbInput->notify();
}

// Our modifier bits (Ctrl, Shift, Alt, GUI) are the left modifiers in the HID report.
void kbPress(uint8_t key, uint8_t mods) {
  if (heldCount < 6) held[heldCount++] = {key, (uint8_t)(mods & 0x0F)};
  kbSend();
}

void kbRelease(uint8_t key, uint8_t mods) {
  for (int i = 0; i < heldCount; i++)
    if (held[i].key == key && held[i].mods == (mods & 0x0F)) {
      held[i] = held[--heldCount];
      break;
    }
  kbSend();
}

void mediaSend(uint16_t usage) {
  if (!bleConnected) return;
  uint8_t r[2] = {(uint8_t)(usage & 0xFF), (uint8_t)(usage >> 8)};
  mediaInput->setValue(r, 2);
  mediaInput->notify();
}

// ---------------------------------------------------------------- MIDI

class MidiCB : public NimBLECharacteristicCallbacks {
  void onRead(NimBLECharacteristic *c, NimBLEConnInfo &ci) override { c->setValue((uint8_t *)"", 0); }
};

void bleMidiBegin() {
  bleInitCommon(DEVICE_NAME " MIDI", true);
  NimBLEService *svc = bleServer->createService(MIDI_SERVICE);
  midiChar = svc->createCharacteristic(MIDI_CHAR, NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::WRITE_NR | NIMBLE_PROPERTY::NOTIFY);
  midiChar->setCallbacks(new MidiCB());
  NimBLEService *bat = bleServer->createService("180F");
  battChar = bat->createCharacteristic("2A19", NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY);
  battChar->setValue(&vbatPct, 1);
  bleAdvertise(NimBLEUUID(MIDI_SERVICE), 0x0000, DEVICE_NAME " MIDI");
}

static void midiSend(uint8_t status, uint8_t d1, int d2 = -1) {
  if (!bleConnected) return;
  uint16_t ts = millis() & 0x1FFF;
  uint8_t p[5] = {(uint8_t)(0x80 | (ts >> 7)), (uint8_t)(0x80 | (ts & 0x7F)), status, (uint8_t)(d1 & 0x7F), (uint8_t)(d2 & 0x7F)};
  midiChar->setValue(p, d2 < 0 ? 4 : 5);
  midiChar->notify();
}

void midiCC(uint8_t ch, uint8_t cc, uint8_t v) { midiSend(0xB0 | ((ch - 1) & 0x0F), cc, v); }
void midiNoteOn(uint8_t ch, uint8_t n, uint8_t v) { midiSend(0x90 | ((ch - 1) & 0x0F), n, v); }
void midiNoteOff(uint8_t ch, uint8_t n) { midiSend(0x80 | ((ch - 1) & 0x0F), n, 0); }
void midiPC(uint8_t ch, uint8_t p) { midiSend(0xC0 | ((ch - 1) & 0x0F), p); }

// ---------------------------------------------------------------- battery

void bleBatteryUpdate() {
  static uint8_t last = 255;
  if (vbatPct == last) return;
  last = vbatPct;
  if (hid) hid->setBatteryLevel(vbatPct, bleConnected);
  if (battChar) { battChar->setValue(&vbatPct, 1); if (bleConnected) battChar->notify(); }
}
