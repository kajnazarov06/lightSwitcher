#pragma once
#include <esp_http_server.h>
#include "../../core/IComponent.h"
#include "../../app/ArmBoard.h"
#include "../../storage/SettingsStore.h"
#include "../DeviceAuth.h"
#include "http/Router.h"
#include "middleware/RequireToken.h"
#include "controllers/ButtonsController.h"
#include "controllers/InfoController.h"
#include "controllers/PairingController.h"
#include "controllers/SettingsController.h"
#include "controllers/SetupPageController.h"
#include "controllers/StateController.h"
#include "StateSocket.h"

// JSON HTTP API and state WebSocket on one port (ESP-IDF's esp_http_server; Arduino's WebServer
// can't share its port with a WebSocket). Requests are handled in the server's own task, one at
// a time, so a slow client never delays the wall buttons. Endpoints are listed in Routes.cpp.
//
// Create only one: the server's route matcher has no context argument.
class ApiServer : public IComponent {
public:
  ApiServer(DeviceAuth& auth, ArmBoard& arms, SettingsStore& settings, uint16_t port);

  bool begin() override;  // after WiFi was started (it needs the network stack, not a connection)
  const char* name() const override { return "API"; }

  void poll() { _socket.poll(); }  // call every loop()

private:
  static esp_err_t handle(httpd_req_t* request);
  static esp_err_t handleError(httpd_req_t* request, httpd_err_code_t error);
  static bool      matchUri(const char* route, const char* uri, size_t pathLength);

  void registerRoutes();  // defined in Routes.cpp

  uint16_t       _port;
  httpd_handle_t _server = nullptr;
  Router         _router;
  RequireToken   _requireToken;
  StateSocket    _socket;

  ButtonsController   _buttons;
  InfoController      _info;
  PairingController   _pairing;
  SettingsController  _settings;
  SetupPageController _setupPage;
  StateController     _state;
};
