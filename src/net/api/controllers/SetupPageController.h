#pragma once
#include "../http/HttpRequest.h"
#include "../http/HttpResponse.h"
#include "../../DeviceAuth.h"
#include "../../../storage/SettingsStore.h"

// GET /  the setup page for people. Shows the pairing code after the setup button was pressed.
class SetupPageController {
public:
  SetupPageController(const DeviceAuth& auth, const SettingsStore& settings)
    : _auth(auth), _settings(settings) {}

  void show(HttpRequest& request, HttpResponse& response);

private:
  const DeviceAuth&    _auth;
  const SettingsStore& _settings;
};
