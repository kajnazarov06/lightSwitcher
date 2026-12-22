#pragma once
#include <Preferences.h>
#include "../core/IComponent.h"

// Device settings that can be changed at runtime (through the API).
struct DeviceSettings {
  String name;      // shown in the app
  String timeZone;  // IANA name; the board itself works in UTC
};

// Keeps the device settings in the ESP32 flash (NVS), so they survive power cuts.
// After begin() only the web server task uses it.
class SettingsStore : public IComponent {
public:
  bool begin() override;
  const char* name() const override { return "Settings"; }

  const DeviceSettings& settings() const { return _settings; }

  // Replaces the current settings. False when they could not be written to flash.
  bool save(const DeviceSettings& settings);

private:
  Preferences    _prefs;
  DeviceSettings _settings;
};
