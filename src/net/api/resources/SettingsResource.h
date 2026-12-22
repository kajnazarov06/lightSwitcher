#pragma once
#include <ArduinoJson.h>
#include "../../../storage/SettingsStore.h"

// JSON shape of the device settings:  {"name":"Hallway switch", "tz":"Asia/Ho_Chi_Minh"}
namespace SettingsResource {
  void toJson(const DeviceSettings& settings, JsonObject json);

  // Applies the fields present in `json` to `settings`. Other fields are ignored: the backend
  // sends the same body to every device type, also "brightness" and "snooze_min".
  // Returns an error message, or nullptr when the body is valid.
  const char* fromJson(JsonObjectConst json, DeviceSettings& settings);
}
