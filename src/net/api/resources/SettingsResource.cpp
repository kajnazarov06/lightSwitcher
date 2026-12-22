#include "SettingsResource.h"

namespace {
  constexpr size_t MAX_NAME_LENGTH      = 64;  // same limit as the backend
  constexpr size_t MAX_TIME_ZONE_LENGTH = 48;  // longest IANA names are ~30 characters

  // Counts characters, not bytes: "Гостиная" is 8.
  size_t utf8Length(const char* text) {
    size_t length = 0;
    for (; *text != '\0'; text++) {
      if ((*text & 0xC0) != 0x80) length++;
    }
    return length;
  }

  bool isText(JsonVariantConst value, size_t maxLength) {
    if (!value.is<const char*>()) return false;
    const size_t length = utf8Length(value.as<const char*>());
    return length > 0 && length <= maxLength;
  }
}

void SettingsResource::toJson(const DeviceSettings& settings, JsonObject json) {
  json["name"] = settings.name;
  json["tz"]   = settings.timeZone;
}

const char* SettingsResource::fromJson(JsonObjectConst json, DeviceSettings& settings) {
  JsonVariantConst name     = json["name"];
  JsonVariantConst timeZone = json["tz"];

  if (!name.isNull() && !isText(name, MAX_NAME_LENGTH)) return "name must be a string of 1 - 64 characters";
  if (!timeZone.isNull() && !isText(timeZone, MAX_TIME_ZONE_LENGTH)) {
    return "tz must be a time zone name like \"Asia/Ho_Chi_Minh\"";
  }

  if (!name.isNull())     settings.name     = name.as<const char*>();
  if (!timeZone.isNull()) settings.timeZone = timeZone.as<const char*>();
  return nullptr;
}
