#include "Discovery.h"
#include <ESPmDNS.h>
#include "DeviceIdentity.h"
#include "../config/Settings.h"

namespace {
  constexpr const char*   SERVICE           = "smartclock";
  constexpr const char*   PROTOCOL          = "tcp";
  constexpr unsigned long RETRY_INTERVAL_MS = 10000;

  void advertisePaired(bool paired) {
    MDNS.addServiceTxt(SERVICE, PROTOCOL, "paired", paired ? "1" : "0");
  }
}

void Discovery::poll(bool wifiConnected, bool paired) {
  if (!_started) {
    if (!wifiConnected) return;
    if (_lastAttemptMs != 0 && millis() - _lastAttemptMs < RETRY_INTERVAL_MS) return;
    _lastAttemptMs = millis();
    _started = start(paired);
    if (!_started) Serial.println("[mDNS] FAILED, will retry");
  } else if (paired != _paired) {
    advertisePaired(paired);
  }
  _paired = paired;
}

bool Discovery::start(bool paired) {
  const String id = DeviceIdentity::id();
  if (!MDNS.begin(id.c_str())) return false;

  if (!MDNS.addService(SERVICE, PROTOCOL, Settings::API_PORT)) {
    MDNS.end();
    return false;
  }
  MDNS.addServiceTxt(SERVICE, PROTOCOL, "id", id.c_str());
  MDNS.addServiceTxt(SERVICE, PROTOCOL, "type", Settings::DEVICE_TYPE);
  MDNS.addServiceTxt(SERVICE, PROTOCOL, "fw", Settings::FIRMWARE_VERSION);
  MDNS.addServiceTxt(SERVICE, PROTOCOL, "buttons", String(Settings::ARM_COUNT).c_str());
  advertisePaired(paired);
  Serial.printf("[mDNS] http://%s.local/\n", id.c_str());
  return true;
}
