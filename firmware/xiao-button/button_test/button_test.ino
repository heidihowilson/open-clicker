// SPDX-License-Identifier: MIT
#include <Adafruit_TinyUSB.h>
#include <bluefruit.h>
#include <atomic>
#include "ButtonLogic.h"

// Arduino D0 is P0.02, not Arduino pin 2.
constexpr uint8_t switchPin = 0;
constexpr uint8_t reportId = 1;
const uint8_t reportMap[] = {
    TUD_HID_REPORT_DESC_CONSUMER(HID_REPORT_ID(reportId))};
uint16_t reportLengths[] = {2};
std::atomic<uint32_t> session{0};

class ConsumerHid : public BLEHidGeneric {
 public:
  ConsumerHid() : BLEHidGeneric(1) {}
  bool ready(uint16_t handle) {
    BLEConnection* connection = Bluefruit.Connection(handle);
    return connection && Bluefruit.connected(handle) && connection->secured() &&
           _chr_inputs[0].notifyEnabled(handle);
  }
  void neutralValue() {
    // Attribute value only. Never notify on startup, connect, or disconnect.
    _chr_inputs[0].write16(0);
  }
  bool sendNow(uint16_t handle, uint16_t usage) {
    // Nonblocking SoftDevice call. inputReport() can wait for a queue slot.
    uint16_t length = sizeof(usage);
    ble_gatts_hvx_params_t params = {};
    params.handle = _chr_inputs[0].handles().value_handle;
    params.type = BLE_GATT_HVX_NOTIFICATION;
    params.p_len = &length;
    params.p_data = reinterpret_cast<uint8_t*>(&usage);
    const uint32_t status = sd_ble_gatts_hvx(handle, &params);
    neutralValue();
    return status == NRF_SUCCESS;
  }
};
ConsumerHid hid;
ButtonLogic button;

void bleEvent(ble_evt_t* event) {
  // Run in the BLE task, not the delayed peripheral callback queue.
  if (event->header.evt_id == BLE_GAP_EVT_CONNECTED ||
      event->header.evt_id == BLE_GAP_EVT_DISCONNECTED) {
    session.fetch_add(1);
  }
}

struct Transport {
  uint16_t handle;
  uint32_t generation;
  bool current() const {
    return session.load() == generation && Bluefruit.connected(handle);
  }
  bool send(uint16_t usage) {
    if (!current() || !hid.ready(handle)) return false;
    return hid.sendNow(handle, usage);
  }
  void disconnect() {
    if (current()) Bluefruit.disconnect(handle);
  }
};

void halt() {
  // Fail closed. Do not advertise a partly configured service.
  while (true) delay(1000);
}

void setup() {
  pinMode(switchPin, INPUT_PULLUP);
  if (!Bluefruit.begin(1, 0)) halt();
  Bluefruit.autoConnLed(false);
  Bluefruit.setName("Open Clicker Button");
  Bluefruit.setAppearance(BLE_APPEARANCE_GENERIC_HID);
  // USB-powered, supervised bench pairing only; no display or passkey input.
  Bluefruit.Security.setIOCaps(false, false, false);
  Bluefruit.Security.setMITM(false);
  Bluefruit.setEventCallback(bleEvent);
  Bluefruit.Periph.setConnInterval(9, 12);
  hid.setReportLen(reportLengths);
  hid.setReportMap(reportMap, sizeof(reportMap));
  if (hid.begin() != ERROR_NONE) halt();
  hid.neutralValue();
  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_GENERIC_HID);
  Bluefruit.Advertising.addService(hid);
  Bluefruit.ScanResponse.addName();
  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.setInterval(32, 244);
  Bluefruit.Advertising.setFastTimeout(30);
  Bluefruit.Advertising.start(0);
}

void loop() {
  // Keep the BLE task from deleting/reusing a connection during this sample.
  // Interrupts stay enabled. Every call in this section must be nonblocking.
  vTaskSuspendAll();
  const uint32_t generation = session.load();
  const uint16_t handle = Bluefruit.connHandle();
  Transport transport{handle, generation};
  const bool ready = transport.current() && hid.ready(handle);
  button.update(millis(), digitalRead(switchPin) == LOW, ready,
                generation, transport);
  xTaskResumeAll();
  delay(1);
}
