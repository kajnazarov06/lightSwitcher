#include "SettingsController.h"
#include "../resources/SettingsResource.h"

void SettingsController::show(HttpRequest&, HttpResponse& response) {
  JsonDocument body;
  SettingsResource::toJson(_store.settings(), body.to<JsonObject>());
  response.json(200, body);
}

void SettingsController::update(HttpRequest& request, HttpResponse& response) {
  JsonDocument input = request.json();
  if (!input.is<JsonObject>()) return response.error(400, "body must be a JSON object");

  DeviceSettings settings = _store.settings();
  if (const char* error = SettingsResource::fromJson(input.as<JsonObjectConst>(), settings)) {
    return response.error(422, error);
  }
  if (!_store.save(settings)) return response.error(500, "could not save the settings");

  show(request, response);
}
