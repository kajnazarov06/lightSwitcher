#include "HttpRequest.h"

namespace {
  constexpr const char* BEARER_PREFIX    = "Bearer ";
  constexpr size_t      MAX_BODY_LENGTH  = 1024;
}

bool HttpRequest::readBody() {
  if (_request->content_len > MAX_BODY_LENGTH) return false;

  std::vector<char> buffer(_request->content_len + 1, '\0');
  size_t received = 0;
  while (received < _request->content_len) {
    const int count = httpd_req_recv(_request, buffer.data() + received, _request->content_len - received);
    if (count <= 0) return false;
    received += count;
  }
  _body = buffer.data();
  return true;
}

String HttpRequest::path() const {
  const String uri = _request->uri;
  const int queryStart = uri.indexOf('?');
  return queryStart < 0 ? uri : uri.substring(0, queryStart);
}

String HttpRequest::header(const char* name) const {
  const size_t length = httpd_req_get_hdr_value_len(_request, name);
  if (length == 0) return String();
  std::vector<char> value(length + 1, '\0');
  if (httpd_req_get_hdr_value_str(_request, name, value.data(), value.size()) != ESP_OK) return String();
  return String(value.data());
}

String HttpRequest::bearerToken() const {
  const String authorization = header("Authorization");
  if (!authorization.startsWith(BEARER_PREFIX)) return String();
  return authorization.substring(strlen(BEARER_PREFIX));
}

JsonDocument HttpRequest::json() const {
  JsonDocument document;
  if (deserializeJson(document, _body)) document.clear();
  return document;
}
