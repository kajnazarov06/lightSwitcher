#pragma once
#include <vector>
#include <Arduino.h>
#include <ArduinoJson.h>
#include <esp_http_server.h>

// Read-only view of the request being handled.
class HttpRequest {
public:
  explicit HttpRequest(httpd_req_t* request) : _request(request) {}

  // Reads the body into memory. False when it is too large or didn't arrive.
  bool readBody();

  httpd_method_t method() const { return (httpd_method_t)_request->method; }
  const char*    methodName() const { return http_method_str((enum http_method)_request->method); }
  String         path() const;  // without the query string
  String         header(const char* name) const;

  // Value of the index-th "{name}" segment of the route path.
  const String& param(size_t index) const { return _params[index]; }
  void          setParams(const std::vector<String>& params) { _params = params; }

  // Token from "Authorization: Bearer <token>", empty when missing.
  String bearerToken() const;

  // Body parsed as JSON. Bad or missing JSON gives an empty document.
  JsonDocument json() const;

private:
  httpd_req_t*        _request;
  std::vector<String> _params;
  String              _body;
};
