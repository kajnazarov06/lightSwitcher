#include "SettingsStore.h"
#include "../config/Settings.h"

namespace {
  constexpr const char* KEY_NAME      = "name";
  constexpr const char* KEY_TIME_ZONE = "tz";
}

bool SettingsStore::begin() {
  _settings.name     = Settings::DEVICE_NAME;
  _settings.timeZone = Settings::TIME_ZONE;
  if (!_prefs.begin("settings", false)) return false;

  if (_prefs.isKey(KEY_NAME))      _settings.name     = _prefs.getString(KEY_NAME);
  if (_prefs.isKey(KEY_TIME_ZONE)) _settings.timeZone = _prefs.getString(KEY_TIME_ZONE);
  return true;
}

bool SettingsStore::save(const DeviceSettings& settings) {
  // The backend pushes all settings every time, so skip values that didn't change (flash wear).
  if (settings.name != _settings.name) {
    if (_prefs.putString(KEY_NAME, settings.name) == 0) return false;
    _settings.name = settings.name;
  }
  if (settings.timeZone != _settings.timeZone) {
    if (_prefs.putString(KEY_TIME_ZONE, settings.timeZone) == 0) return false;
    _settings.timeZone = settings.timeZone;
  }
  return true;
}
