#pragma once
#include "../http/HttpRequest.h"
#include "../http/HttpResponse.h"
#include "../../../app/ArmBoard.h"

// POST /api/buttons/{id}/press  pushes the light's switch with its servo arm, like its wall button does
//   -> {"button":1} as soon as the push is accepted; 404 unknown button.
//   No "on": the board can't know whether the light is on.
class ButtonsController {
public:
  explicit ButtonsController(ArmBoard& arms) : _arms(arms) {}

  void press(HttpRequest& request, HttpResponse& response);

private:
  ArmBoard& _arms;
};
