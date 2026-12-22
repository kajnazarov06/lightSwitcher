#pragma once
#include <esp_http_server.h>
#include "../DeviceAuth.h"
#include "../../storage/SettingsStore.h"

// WS /ws?token=<token>  (same port as the HTTP API)
//
// Pushes {"type":"state", ...state, "api_version":1} right after connecting and then every 60 s.
// Pings are answered by the ESP-IDF server itself, which is how the backend sees the board is online.
// One-way: messages from the client are ignored.
class StateSocket {
public:
  StateSocket(const DeviceAuth& auth, const SettingsStore& settings) : _auth(auth), _settings(settings) {}

  // Register before the other routes.
  void begin(httpd_handle_t server);
  void poll();           // call every loop()
  void disconnectAll();  // from a request handler, after the token changed

  // Is `uri` "/ws?token=..." with a valid token? Must be decided before the route matches: this
  // ESP-IDF build does the WebSocket handshake without asking the handler first.
  bool accepts(const char* uri) const;

private:
  static esp_err_t onMessage(httpd_req_t* request);
  static void      pushDue(void* self);  // in the web server task

  template <typename Action>
  void forEachClient(Action action);

  const DeviceAuth&    _auth;
  const SettingsStore& _settings;
  httpd_handle_t       _server      = nullptr;
  unsigned long        _lastCheckMs = 0;  // loop() only
  unsigned long        _lastPushMs  = 0;  // web server task only
};
