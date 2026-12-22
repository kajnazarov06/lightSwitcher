#include "HttpResponse.h"
#include "../../../config/Settings.h"

namespace {
  const char* statusLine(int status) {
    switch (status) {
      case 200: return "200 OK";
      case 400: return "400 Bad Request";
      case 401: return "401 Unauthorized";
      case 404: return "404 Not Found";
      case 405: return "405 Method Not Allowed";
      case 422: return "422 Unprocessable Content";
      case 426: return "426 Upgrade Required";
      case 429: return "429 Too Many Requests";
      default:  return "500 Internal Server Error";
    }
  }
}

void HttpResponse::json(int status, JsonDocument& body) {
  body["api_version"] = Settings::API_VERSION;
  String text;
  serializeJson(body, text);
  send(status, "application/json", text);
}

void HttpResponse::error(int status, const char* message) {
  JsonDocument body;
  body["error"] = message;
  json(status, body);
}

void HttpResponse::html(const String& page) {
  send(200, "text/html; charset=utf-8", page);
}

void HttpResponse::send(int status, const char* contentType, const String& body) {
  _status = status;
  httpd_resp_set_status(_request, statusLine(status));
  httpd_resp_set_type(_request, contentType);
  httpd_resp_set_hdr(_request, "Cache-Control", "no-store");
  httpd_resp_send(_request, body.c_str(), body.length());
}
