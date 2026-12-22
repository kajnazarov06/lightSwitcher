#include "ButtonsController.h"

namespace {
  constexpr uint32_t MAX_ID = 65535;

  // 0 (never a button) unless `text` is a plain number.
  uint32_t parseId(const String& text) {
    uint32_t id = 0;
    for (size_t i = 0; i < text.length(); i++) {
      if (!isDigit(text[i])) return 0;
      id = id * 10 + (text[i] - '0');
      if (id > MAX_ID) return 0;
    }
    return id;
  }
}

void ButtonsController::press(HttpRequest& request, HttpResponse& response) {
  const uint32_t id = parseId(request.param(0));
  if (!_arms.press(id)) return response.error(404, "no such button");

  JsonDocument body;
  body["button"] = id;
  response.json(200, body);
}
