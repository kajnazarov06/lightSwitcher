#pragma once
#include "../http/HttpRequest.h"
#include "../http/HttpResponse.h"
#include "../../DeviceAuth.h"
#include "../StateSocket.h"

// POST /api/pair/start    make a pairing code -> {"expires_in":120}; the setup button reveals it
// POST /api/pair/confirm  {"code":"123456"} -> {"token":"..."}
//                         401 {"attempts_left"} wrong code, 429 {"retry_after"} locked
// POST /api/unpair        forget the paired backend (needs the token)
class PairingController {
public:
  PairingController(DeviceAuth& auth, StateSocket& socket) : _auth(auth), _socket(socket) {}

  void start  (HttpRequest& request, HttpResponse& response);
  void confirm(HttpRequest& request, HttpResponse& response);
  void unpair (HttpRequest& request, HttpResponse& response);

private:
  void replyLocked(HttpResponse& response);  // 429 with retry_after

  DeviceAuth&  _auth;
  StateSocket& _socket;
};
