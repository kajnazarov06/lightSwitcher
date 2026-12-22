#pragma once
#include <ArduinoJson.h>
#include "../../../storage/SettingsStore.h"

// JSON shape of the board's state, for GET /api/state and the WebSocket:
//   {"time":"2026-12-18T07:30:00Z", "tz":"Asia/Ho_Chi_Minh", "wifi_rssi":-52, "uptime_s":3600}
// `time` is UTC, null until the network time is known. The lights are not part of it on purpose:
// the arms only push switches, so the board doesn't know whether a light is on.
namespace StateResource {
  void toJson(const DeviceSettings& settings, JsonObject json);
}
