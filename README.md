# Light Switcher

ESP32-C3 SuperMini firmware for a wall switch board: each button makes a servo arm push one light switch, at the wall or from the
Smart Home app. The wall buttons work without WiFi.

It implements the `type: "switch"` part of the "Device local API contract" in the backend's `CLAUDE.md`
(`smartHome/CLAUDE.md`). The endpoints are listed in `src/net/api/Routes.cpp`.

## Wiring

| Part | ESP32 pin |
|---|---|
| Light 1: push button (other leg to GND) / servo signal | GPIO 3 / GPIO 5 |
| Light 2: push button (other leg to GND) / servo signal | GPIO 4 / GPIO 6 |
| Setup button | BOOT button on the board (GPIO 9) |
| Status LED | LED on the board (GPIO 8) |

- Use **momentary** push buttons, not on/off rocker switches.
- Power the servos from a 5 V supply that can deliver their peak current (not from the 3.3 V pin) and connect its GND
  to the ESP32's GND.
- Each arm has its own rest and press angle in `ARMS` in `src/config/Settings.h`.
- To add a light, add a line at the end of `ARMS` in `src/config/Settings.h` and pair the board again.

## Install

1. Arduino IDE 2 with **esp32 by Espressif Systems** 3.x and the **ArduinoJson** 7.x library.
2. Copy `src/config/Secrets.example.h` to `src/config/Secrets.h` and fill in the WiFi name and password (2.4 GHz).
3. Board **ESP32C3 Dev Module**, **Tools > USB CDC On Boot: Enabled** (otherwise the Serial Monitor stays empty), port
   `/dev/cu.usbmodem...`, then Upload. The Serial Monitor (115200 baud) prints the board's address.

## Pairing

1. In the app choose **Add device** and pick the board, or enter its IP address. The status LED blinks fast.
2. Press the **BOOT** button once.
3. Open `http://<board IP>/` (or `http://switch-xxxxxx.local/`) and type the 6-digit code into the app. The code is
   also printed on the Serial Monitor.

The code is valid for 2 minutes. Five wrong codes lock pairing for 5 minutes.

| Status LED | Meaning |
|---|---|
| Off | Everything is fine |
| Fast blinking | Waiting for pairing |
| Short flash every 2 s | No WiFi; the board keeps retrying |

## Good to know

- At power-up the arms move to their rest angle; the lights stay as they are.
- A press during a move is done right after it; more presses during the same move count as one.
- The board doesn't know whether a light is on, so it never reports it.
- All requests are plain HTTP, for a trusted home network only.
# lightSwitcher
