#include "InfoController.h"
#include "../../DeviceIdentity.h"
#include "../../../config/Settings.h"

void InfoController::show(HttpRequest&, HttpResponse& response) {
  JsonDocument body;
  body["id"]     = DeviceIdentity::id();
  body["type"]   = Settings::DEVICE_TYPE;
  body["name"]   = _settings.settings().name;
  body["fw"]     = Settings::FIRMWARE_VERSION;
  body["mac"]    = DeviceIdentity::macAddress();
  body["paired"] = _auth.isPaired();
  body["capabilities"].add("switch");

  JsonArray buttons = body["buttons"].to<JsonArray>();
  for (size_t i = 0; i < Settings::ARM_COUNT; i++) {
    JsonObject button = buttons.add<JsonObject>();
    button["id"]   = i + 1;
    button["name"] = Settings::ARMS[i].name;
  }

  response.json(200, body);
}
