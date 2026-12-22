#pragma once
#include "../http/HttpRequest.h"
#include "../http/HttpResponse.h"
#include "../../DeviceAuth.h"
#include "../../../storage/SettingsStore.h"

// GET /api/info  (public)
//   {"id":"switch-a1b2c3", "type":"switch", "name":"Light switch", "fw":"0.1.0", "mac":"...",
//    "paired":false, "capabilities":["switch"], "buttons":[{"id":1, "name":"Light 1"}, ...]}
class InfoController {
public:
  InfoController(const DeviceAuth& auth, const SettingsStore& settings)
    : _auth(auth), _settings(settings) {}

  void show(HttpRequest& request, HttpResponse& response);

private:
  const DeviceAuth&    _auth;
  const SettingsStore& _settings;
};
