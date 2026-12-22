#include "WifiConnection.h"

namespace {
  // The ESP32 reconnects by itself after most errors; this catches the ones where it gives up.
  constexpr unsigned long RETRY_INTERVAL_MS = 30000;
}

bool WifiConnection::begin() {
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);  // modem sleep delays incoming requests by up to ~300 ms
  WiFi.setAutoReconnect(true);
  WiFi.begin(_ssid, _password);
  _lastAttemptMs = millis();
  Serial.printf("[WiFi] connecting to \"%s\"\n", _ssid);
  return true;
}

void WifiConnection::poll() {
  const bool connected = WiFi.status() == WL_CONNECTED;

  if (connected != _connected) {
    _connected = connected;
    _lastAttemptMs = millis();
    if (connected) Serial.printf("[WiFi] connected, http://%s/ (RSSI %d dBm)\n", WiFi.localIP().toString().c_str(), WiFi.RSSI());
    else           Serial.println("[WiFi] connection lost");
  }

  if (!connected && millis() - _lastAttemptMs >= RETRY_INTERVAL_MS) {
    _lastAttemptMs = millis();
    Serial.println("[WiFi] retrying");
    WiFi.disconnect();
    WiFi.begin(_ssid, _password);
  }
}
