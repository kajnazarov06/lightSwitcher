#include "StateSocket.h"
#include "http/HttpResponse.h"
#include "resources/StateResource.h"
#include "../../config/Settings.h"

namespace {
  constexpr const char*   ENDPOINT          = "/ws";
  constexpr unsigned long PUSH_INTERVAL_MS  = 60000;
  constexpr unsigned long CHECK_INTERVAL_MS = 500;  // how soon a new client gets its first state
  constexpr size_t        MAX_MESSAGE_BYTES = 256;

  // Session context of clients that already got their first state.
  int greeted;
  void keepContext(void*) {}  // it's a static: nothing to free
}

void StateSocket::begin(httpd_handle_t server) {
  _server = server;
  httpd_uri_t route  = {};
  route.uri          = ENDPOINT;
  route.method       = HTTP_GET;
  route.handler      = onMessage;
  route.is_websocket = true;
  httpd_register_uri_handler(server, &route);
}

bool StateSocket::accepts(const char* uri) const {
  const char* query = strchr(uri, '?');
  if (query == nullptr || strncmp(uri, ENDPOINT, query - uri) != 0 || (size_t)(query - uri) != strlen(ENDPOINT)) return false;

  char token[80];
  return httpd_query_key_value(query + 1, "token", token, sizeof(token)) == ESP_OK && _auth.verifyToken(token);
}

void StateSocket::poll() {
  if (_server == nullptr || millis() - _lastCheckMs < CHECK_INTERVAL_MS) return;
  _lastCheckMs = millis();
  httpd_queue_work(_server, pushDue, this);  // sockets are only touched by the web server task
}

esp_err_t StateSocket::onMessage(httpd_req_t* request) {
  if (httpd_ws_get_fd_info(request->handle, httpd_req_to_sockfd(request)) != HTTPD_WS_CLIENT_WEBSOCKET) {
    HttpResponse(request).error(426, "this is a WebSocket endpoint");
    return ESP_OK;
  }

  // Read the frame away, otherwise the next one can't be parsed. Returning an error disconnects.
  uint8_t buffer[MAX_MESSAGE_BYTES];
  httpd_ws_frame_t frame = {};
  esp_err_t result = httpd_ws_recv_frame(request, &frame, 0);  // 0: only its length
  if (result != ESP_OK || frame.len == 0) return result;
  if (frame.len > sizeof(buffer)) return ESP_FAIL;
  frame.payload = buffer;
  return httpd_ws_recv_frame(request, &frame, sizeof(buffer));
}

template <typename Action>
void StateSocket::forEachClient(Action action) {
  int    sockets[CONFIG_LWIP_MAX_SOCKETS];
  size_t count = CONFIG_LWIP_MAX_SOCKETS;
  if (httpd_get_client_list(_server, &count, sockets) != ESP_OK) return;
  for (size_t i = 0; i < count; i++) {
    if (httpd_ws_get_fd_info(_server, sockets[i]) == HTTPD_WS_CLIENT_WEBSOCKET) action(sockets[i]);
  }
}

void StateSocket::pushDue(void* self) {
  StateSocket& stateSocket = *static_cast<StateSocket*>(self);
  const bool everyone = millis() - stateSocket._lastPushMs >= PUSH_INTERVAL_MS;
  if (everyone) stateSocket._lastPushMs = millis();

  String text;
  stateSocket.forEachClient([&](int socket) {
    const bool isNew = httpd_sess_get_ctx(stateSocket._server, socket) == nullptr;
    if (!isNew && !everyone) return;

    if (text.isEmpty()) {
      JsonDocument body;
      body["type"] = "state";
      StateResource::toJson(stateSocket._settings.settings(), body.as<JsonObject>());
      body["api_version"] = Settings::API_VERSION;
      serializeJson(body, text);
    }
    httpd_ws_frame_t frame = {};
    frame.type    = HTTPD_WS_TYPE_TEXT;
    frame.payload = (uint8_t*)text.c_str();
    frame.len     = text.length();
    if (httpd_ws_send_frame_async(stateSocket._server, socket, &frame) != ESP_OK) {
      httpd_sess_trigger_close(stateSocket._server, socket);
    } else if (isNew) {
      httpd_sess_set_ctx(stateSocket._server, socket, &greeted, keepContext);
      Serial.println("[WS] client connected");
    }
  });
}

void StateSocket::disconnectAll() {
  forEachClient([this](int socket) { httpd_sess_trigger_close(_server, socket); });
}
