#include "StateResource.h"
#include <time.h>
#include <WiFi.h>
#include <esp_timer.h>

namespace {
  constexpr time_t EARLIEST_VALID_TIME = 1767225600;  // 2026-01-01: before it, NTP hasn't answered yet
}

void StateResource::toJson(const DeviceSettings& settings, JsonObject json) {
  const time_t now = time(nullptr);
  if (now >= EARLIEST_VALID_TIME) {
    struct tm utc;
    gmtime_r(&now, &utc);
    char text[24];
    strftime(text, sizeof(text), "%Y-%m-%dT%H:%M:%SZ", &utc);
    json["time"] = text;
  } else {
    json["time"] = nullptr;
  }
  json["tz"]        = settings.timeZone;
  json["wifi_rssi"] = WiFi.RSSI();
  json["uptime_s"]  = esp_timer_get_time() / 1000000;  // millis() would wrap after 49 days
}
