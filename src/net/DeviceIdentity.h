#pragma once
#include <Arduino.h>
#include <esp_mac.h>

// Stable per-device identity from the WiFi MAC. Works before WiFi is started.
namespace DeviceIdentity {
  inline String macAddress() {
    uint8_t mac[6] = {};
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    char text[18];
    snprintf(text, sizeof(text), "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return String(text);
  }

  // "switch-a1b2c3"
  inline String id() {
    String mac = macAddress();
    mac.replace(":", "");
    mac.toLowerCase();
    return "switch-" + mac.substring(6);
  }
}
