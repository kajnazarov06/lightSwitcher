#pragma once
#include <Arduino.h>

// Advertises the board via mDNS as "_smartclock._tcp" (the service the backend scans for)
// and http://<id>.local.
class Discovery {
public:
  // Call every loop(): starts mDNS once WiFi is up and keeps the `paired` record current.
  void poll(bool wifiConnected, bool paired);

private:
  bool start(bool paired);

  bool          _started       = false;
  bool          _paired        = false;  // last value advertised
  unsigned long _lastAttemptMs = 0;
};
