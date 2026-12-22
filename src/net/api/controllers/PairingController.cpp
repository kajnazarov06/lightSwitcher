#include "PairingController.h"

void PairingController::start(HttpRequest&, HttpResponse& response) {
  const uint32_t expiresIn = _auth.startPairing();
  if (expiresIn == 0) return replyLocked(response);

  JsonDocument body;
  body["expires_in"] = expiresIn;
  response.json(200, body);
}

void PairingController::confirm(HttpRequest& request, HttpResponse& response) {
  JsonDocument input = request.json();
  const char* code = input["code"] | "";  // bad JSON -> empty code -> wrong code

  JsonDocument body;
  String token;
  switch (_auth.confirmPairing(code, token)) {
    case DeviceAuth::PairResult::Ok:
      _socket.disconnectAll();  // they were opened with the previous token
      body["token"] = token;
      return response.json(200, body);
    case DeviceAuth::PairResult::WrongCode:
      body["error"]         = "wrong code";
      body["attempts_left"] = _auth.attemptsLeft();
      return response.json(401, body);
    case DeviceAuth::PairResult::LockedOut:
      return replyLocked(response);
    case DeviceAuth::PairResult::StorageError:
      return response.error(500, "could not save the token");
  }
}

void PairingController::unpair(HttpRequest&, HttpResponse& response) {
  if (!_auth.unpair()) return response.error(500, "could not remove the token");
  _socket.disconnectAll();

  JsonDocument body;
  body["ok"] = true;
  response.json(200, body);
}

void PairingController::replyLocked(HttpResponse& response) {
  JsonDocument body;
  body["error"]       = "locked";
  body["retry_after"] = _auth.retryAfterS();
  response.json(429, body);
}
