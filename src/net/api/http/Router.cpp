#include "Router.h"

namespace {
  // Compares segment by segment; "{name}" takes any non-empty segment.
  bool matches(const char* pattern, const char* path, std::vector<String>& params) {
    while (*pattern != '\0') {
      if (*pattern == '{') {
        pattern = strchr(pattern, '}') + 1;
        const size_t length = strcspn(path, "/");
        if (length == 0) return false;
        params.push_back(String(path).substring(0, length));
        path += length;
      } else if (*pattern++ != *path++) {
        return false;
      }
    }
    return *path == '\0';
  }
}

void Router::get(const char* path, Handler handler, std::initializer_list<IMiddleware*> middleware) {
  _routes.push_back({ HTTP_GET, path, handler, middleware });
}

void Router::post(const char* path, Handler handler, std::initializer_list<IMiddleware*> middleware) {
  _routes.push_back({ HTTP_POST, path, handler, middleware });
}

void Router::put(const char* path, Handler handler, std::initializer_list<IMiddleware*> middleware) {
  _routes.push_back({ HTTP_PUT, path, handler, middleware });
}

void Router::dispatch(HttpRequest& request, HttpResponse& response) const {
  const String path = request.path();
  for (const Route& route : _routes) {
    std::vector<String> params;
    if (route.method != request.method() || !matches(route.path, path.c_str(), params)) continue;

    request.setParams(params);
    for (IMiddleware* step : route.middleware) {
      if (!step->handle(request, response)) return;
    }
    return route.handler(request, response);
  }
  response.error(404, "not found");
}
