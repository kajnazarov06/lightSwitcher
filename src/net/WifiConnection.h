#pragma once
#include <WiFi.h>
#include "../core/IComponent.h"

// Joins a WiFi network in the background: the wall buttons must work from the first
// second, with or without a network. Keeps retrying when the link drops.
class WifiConnection : public IComponent {
public:
  WifiConnection(const char* ssid, const char* password) : _ssid(ssid), _password(password) {}

  bool begin() override;  // doesn't wait for the connection
  const char* name() const override { return "WiFi"; }

  void poll();  // call every loop()
  bool isConnected() const { return _connected; }

private:
  const char*   _ssid;
  const char*   _password;
  bool          _connected     = false;
  unsigned long _lastAttemptMs = 0;
};
