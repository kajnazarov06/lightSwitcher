#include "ApiServer.h"

namespace {
  constexpr size_t         TASK_STACK_BYTES = 8192;
  constexpr int            SOCKET_TIMEOUT_S = 3;  // same as the backend's request timeout
  constexpr const char*    ANY_PATH         = "/*";
  constexpr httpd_method_t METHODS[]        = { HTTP_GET, HTTP_POST, HTTP_PUT, HTTP_DELETE };

  const StateSocket* stateSocket = nullptr;  // for matchUri()
}

ApiServer::ApiServer(DeviceAuth& auth, ArmBoard& arms, SettingsStore& settings, uint16_t port)
  : _port(port),
    _requireToken(auth),
    _socket(auth, settings),
    _buttons(arms),
    _info(auth, settings),
    _pairing(auth, _socket),
    _settings(settings),
    _setupPage(auth, settings),
    _state(settings) {}

bool ApiServer::begin() {
  registerRoutes();
  stateSocket = &_socket;

  httpd_config_t config    = HTTPD_DEFAULT_CONFIG();
  config.server_port       = _port;
  config.stack_size        = TASK_STACK_BYTES;
  config.recv_wait_timeout = SOCKET_TIMEOUT_S;
  config.send_wait_timeout = SOCKET_TIMEOUT_S;
  config.lru_purge_enable  = true;  // idle connections can't keep new ones out
  config.keep_alive_enable = true;  // notice clients that vanished
  config.uri_match_fn      = matchUri;
  if (httpd_start(&_server, &config) != ESP_OK) return false;

  _socket.begin(_server);  // first: routes are tried in order
  for (httpd_method_t method : METHODS) {
    httpd_uri_t route = {};
    route.uri      = ANY_PATH;
    route.method   = method;
    route.handler  = handle;
    route.user_ctx = this;
    httpd_register_uri_handler(_server, &route);
  }
  httpd_register_err_handler(_server, HTTPD_405_METHOD_NOT_ALLOWED, handleError);
  return true;
}

// An unauthorized /ws falls through to the router, which answers 401.
bool ApiServer::matchUri(const char* route, const char* uri, size_t) {
  return strcmp(route, ANY_PATH) == 0 || stateSocket->accepts(uri);
}

esp_err_t ApiServer::handle(httpd_req_t* rawRequest) {
  ApiServer&   self = *static_cast<ApiServer*>(rawRequest->user_ctx);
  HttpRequest  request(rawRequest);
  HttpResponse response(rawRequest);

  const bool complete = request.readBody();
  if (complete) self._router.dispatch(request, response);
  else          response.error(400, "body is too large or incomplete");

  Serial.printf("[API] %s %s -> %d\n", request.methodName(), request.path().c_str(), response.status());
  return complete ? ESP_OK : ESP_FAIL;  // ESP_FAIL closes the connection
}

esp_err_t ApiServer::handleError(httpd_req_t* request, httpd_err_code_t) {
  HttpResponse(request).error(405, "method not allowed");
  return ESP_OK;
}
