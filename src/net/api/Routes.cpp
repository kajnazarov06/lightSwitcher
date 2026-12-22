#include "ApiServer.h"

// Every endpoint of the API (api_version 1), in one place. The contract is in the backend's
// CLAUDE.md, "Device local API contract"; change both (and tools/fake-clock) together.
//
//   GET  /                        public   setup page: status and pairing code
//   GET  /api/info                public   device identity and its buttons
//   POST /api/pair/start          public   make a pairing code, revealed by the setup button
//   POST /api/pair/confirm        public   {"code":"123456"} -> {"token":"..."}
//   POST /api/unpair              token    forget the paired backend
//   GET  /api/state               token    {time, tz, wifi_rssi, uptime_s}
//   GET  /api/settings            token    {name, tz}
//   PUT  /api/settings            token    {"name":"Hallway switch","tz":"Asia/Ho_Chi_Minh"} (any of them)
//   POST /api/buttons/{id}/press  token    push a light switch with its arm -> {"button":1}
//   WS   /ws?token=...            token    pushes the state (StateSocket, not this router)
void ApiServer::registerRoutes() {
  _router.get ("/",                 Router::action(_setupPage, &SetupPageController::show));
  _router.get ("/api/info",         Router::action(_info,      &InfoController::show));
  _router.post("/api/pair/start",   Router::action(_pairing,   &PairingController::start));
  _router.post("/api/pair/confirm", Router::action(_pairing,   &PairingController::confirm));

  _router.post("/api/unpair",             Router::action(_pairing,  &PairingController::unpair),   { &_requireToken });
  _router.get ("/api/state",              Router::action(_state,    &StateController::show),       { &_requireToken });
  _router.get ("/api/settings",           Router::action(_settings, &SettingsController::show),    { &_requireToken });
  _router.put ("/api/settings",           Router::action(_settings, &SettingsController::update),  { &_requireToken });
  _router.post("/api/buttons/{id}/press", Router::action(_buttons,  &ButtonsController::press),    { &_requireToken });

  // Only reached without a valid token in the query: see ApiServer::matchUri().
  _router.get("/ws", [](HttpRequest&, HttpResponse& response) { response.error(401, "unauthorized"); });
}
