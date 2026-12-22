#include "StateController.h"
#include "../resources/StateResource.h"

void StateController::show(HttpRequest&, HttpResponse& response) {
  JsonDocument body;
  StateResource::toJson(_settings.settings(), body.to<JsonObject>());
  response.json(200, body);
}
