# Light Switcher — project rules

ESP32-C3 wall switch board: each button makes a servo arm push one light switch, at the wall or
over the HTTP API. Sister project of `../bedsideRoomStation`; keep the structure and style of both alike.

## Build

- Board: ESP32-C3 SuperMini, as ESP32C3 Dev Module with USB CDC On Boot
  (`esp32:esp32:esp32c3:CDCOnBoot=cdc`), esp32 core 3.x. Only library: ArduinoJson 7.x.
- Arduino CLI (bundled with the IDE):
  `CLI="/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli"`
- Compile check after every code change:
  `"$CLI" compile --fqbn esp32:esp32:esp32c3:CDCOnBoot=cdc .`
- There are no automated tests. The arms move real light switches: never upload to a board unless asked.

## VS Code IntelliSense (include errors)

VS Code resolves includes from `build/intellisense/compile_commands.json`, not from
the real build. If that file is stale, the editor shows "cannot open source file"
errors even though the sketch compiles.

**Rule:** whenever you add, rename or delete a `.cpp`/`.h`/`.ino` file, or install a
new library, regenerate the database before finishing:

```bash
python3 .vscode/gen_intellisense.py
```

Then confirm the new files appear in it, e.g.
`grep -o '"file": "[^"]*<NewFile>.cpp"' build/intellisense/compile_commands.json`.

`.vscode/` and `build/` are gitignored; if `.vscode/` is missing, copy it from `../bedsideRoomStation`.

## Code structure

- `src/core/` interfaces, `src/drivers/` hardware, `src/storage/` NVS, `src/app/` logic,
  `src/net/` WiFi / pairing / HTTP API / mDNS, `src/config/` settings.
- Each module is a class; hardware modules implement `IComponent` (`begin()`, `name()`) and are
  started by the `components[]` list in the `.ino`. Its order matters: arms first (at rest as
  early as possible), `api` after `wifi`.
- Include project headers with relative paths (`"../drivers/ServoArm.h"`); the `.ino` uses `"src/..."`.
- User-tunable values go in `src/config/Settings.h`; internal timings stay in an anonymous
  namespace next to the code that uses them.
- The servo arms, their pins and their angles are the `ARMS` list in `Settings.h`; other pins are in `Pins.h`. The
  API button id is the position in `ARMS` (from 1), so only add arms at the end.
- Secrets live in `src/config/Secrets.h` (gitignored); keep `Secrets.example.h` in sync.
- When adding a library dependency, also add it to the Install section in `README.md`. When
  changing pins, also update its wiring table.

## Behaviour to keep

- The wall buttons work from the first second, without WiFi. Nothing in `loop()` may block: use
  `millis()` and `poll()`, never a long `delay()` or a wait for the network.
- HTTP requests run in the web server's own task, not in `loop()`. State used by both needs a mutex
  (`ArmBoard`, `DeviceAuth`); WebSocket clients are only touched in the server task
  (`httpd_queue_work`).
- After boot the arms go to their rest angle. A servo gets a signal only while it moves.
- `press()` only asks for a move; `poll()` runs it in `loop()`. The API answers without waiting for it.
- The board can't know whether a light is on, so the API never says it (no `on` in the answer to a
  press, nothing in `/api/state` or the WebSocket).
- The pairing code stays hidden until the setup button is pressed. Only the token's SHA-256 is
  stored; never log the token.

## HTTP API layout (`src/net/api/`, Laravel-style)

- `Routes.cpp` — the only place endpoints are listed (method, path, controller, middleware).
- `ApiServer` — owns the server (ESP-IDF `esp_http_server`, not Arduino's `WebServer`), router,
  middleware and controllers; no request logic.
- `StateSocket` — the `/ws` WebSocket on the same port; checks its token before the route matches.
- `http/` — `Router`, `HttpRequest`, `HttpResponse` (adds `api_version`), `IMiddleware`.
- `middleware/` — checks that run before a handler (e.g. `RequireToken`).
- `controllers/` — one class per resource; methods take `(HttpRequest&, HttpResponse&)`.
- `resources/` — JSON shapes and validation (`StateResource`, `SettingsResource`).
- Business logic stays in `src/app/` (e.g. `ArmBoard::press`), not in controllers.
- New endpoint: controller method → route line in `Routes.cpp` → doc line in its header comment.
- A new response status also needs a line in `statusLine()` in `HttpResponse.cpp`, otherwise it is
  sent as 500.

The contract is "Device local API contract" in the backend's `CLAUDE.md`
(`~/PhpstormProjects/smartHome/CLAUDE.md`, the `type: "switch"` parts). An API change must also be
made there and in the backend's `tools/fake-clock`.

## Naming

- Name variables and parameters with whole words that say what they hold:
  `response`, `request`, `settings`, `timeZone`, `component` — never `d`, `r`, `a`,
  `t`, `c`, and no cryptic abbreviations like `ts` or `caps`.
- Only exception: `i` / `j` as plain loop counters.
