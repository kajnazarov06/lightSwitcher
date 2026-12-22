#pragma once
#include <functional>
#include <initializer_list>
#include <vector>
#include "HttpRequest.h"
#include "HttpResponse.h"
#include "IMiddleware.h"

// Maps method + path to a handler, running the route's middleware first.
// "{name}" segments match any value; read them with request.param(0), param(1), ...
//
//   router.post("/api/buttons/{id}/press", Router::action(controller, &ButtonsController::press), { &requireToken });
class Router {
public:
  using Handler = std::function<void(HttpRequest&, HttpResponse&)>;

  void get (const char* path, Handler handler, std::initializer_list<IMiddleware*> middleware = {});
  void post(const char* path, Handler handler, std::initializer_list<IMiddleware*> middleware = {});
  void put (const char* path, Handler handler, std::initializer_list<IMiddleware*> middleware = {});

  // Runs the matching route, or answers 404.
  void dispatch(HttpRequest& request, HttpResponse& response) const;

  // Turns a controller method into a handler: Router::action(controller, &Controller::method).
  template <typename Controller>
  static Handler action(Controller& controller,
                        void (Controller::*method)(HttpRequest&, HttpResponse&)) {
    return [&controller, method](HttpRequest& request, HttpResponse& response) {
      (controller.*method)(request, response);
    };
  }

private:
  struct Route {
    httpd_method_t            method;
    const char*               path;
    Handler                   handler;
    std::vector<IMiddleware*> middleware;
  };

  std::vector<Route> _routes;
};
