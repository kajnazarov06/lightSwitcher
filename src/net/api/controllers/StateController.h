#pragma once
#include "../http/HttpRequest.h"
#include "../http/HttpResponse.h"
#include "../../../storage/SettingsStore.h"

// GET /api/state: time, WiFi, uptime (shape in StateResource.h).
class StateController {
public:
  explicit StateController(const SettingsStore& settings) : _settings(settings) {}

  void show(HttpRequest& request, HttpResponse& response);

private:
  const SettingsStore& _settings;
};
