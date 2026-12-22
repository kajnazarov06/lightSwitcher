#include "SetupPageController.h"
#include "../../DeviceIdentity.h"

namespace {
  String escapeHtml(String text) {
    text.replace("&", "&amp;");
    text.replace("<", "&lt;");
    text.replace(">", "&gt;");
    return text;
  }
}

void SetupPageController::show(HttpRequest&, HttpResponse& response) {
  const DeviceAuth::PairingStatus pairing = _auth.pairingStatus();

  String message;
  if (!pairing.code.isEmpty()) message = "<p>Pairing code</p><p class=code>" + pairing.code + "</p>";
  else if (pairing.active)     message = "<p>Press the setup (BOOT) button on the board to see the pairing code.</p>";
  else if (_auth.isPaired())   message = "<p>Paired. Control the lights from the Smart Home app.</p>";
  else                         message = "<p>Not paired. Choose <b>Add device</b> in the Smart Home app.</p>";

  String page = "<!DOCTYPE html><html lang=en><head><meta charset=utf-8>"
                "<meta name=viewport content='width=device-width,initial-scale=1'>"
                "<meta http-equiv=refresh content=2><title>Light switch</title>"
                "<style>body{font-family:sans-serif;background:#0e1013;color:#e8eaed;text-align:center;padding:15vh 16px}"
                ".code{font-size:56px;letter-spacing:8px;margin:0}.id{color:#9aa0a6}</style></head><body><h1>";
  page += escapeHtml(_settings.settings().name);
  page += "</h1><p class=id>" + DeviceIdentity::id() + "</p>" + message + "</body></html>";
  response.html(page);
}
