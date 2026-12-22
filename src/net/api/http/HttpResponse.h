#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <esp_http_server.h>

// Sends one reply. JSON replies get "api_version".
class HttpResponse {
public:
  explicit HttpResponse(httpd_req_t* request) : _request(request) {}

  void json(int status, JsonDocument& body);
  void error(int status, const char* message);  // {"error": message}
  void html(const String& page);

  int status() const { return _status; }  // 0 until something was sent

private:
  void send(int status, const char* contentType, const String& body);

  httpd_req_t* _request;
  int          _status = 0;
};
