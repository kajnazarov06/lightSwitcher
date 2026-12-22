#pragma once
#include "../http/HttpRequest.h"
#include "../http/HttpResponse.h"
#include "../../../storage/SettingsStore.h"

// GET /api/settings  {"name":"Hallway switch", "tz":"Asia/Ho_Chi_Minh"}
// PUT /api/settings  any of them -> the saved settings; 400 bad JSON, 422 bad value
class SettingsController {
public:
  explicit SettingsController(SettingsStore& store) : _store(store) {}

  void show  (HttpRequest& request, HttpResponse& response);
  void update(HttpRequest& request, HttpResponse& response);

private:
  SettingsStore& _store;
};
