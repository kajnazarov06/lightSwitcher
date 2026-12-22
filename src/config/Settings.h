#pragma once
#include <Arduino.h>

// One light: a wall button and the servo arm that pushes the light's switch.
struct ArmConfig {
  const char* name;        // first name in the app, where it can be renamed (max 64 characters)
  uint8_t     buttonPin;   // push button to GND (internal pull-up)
  uint8_t     servoPin;    // servo signal wire
  uint8_t     restAngle;   // 0 - 180: where the arm waits
  uint8_t     pressAngle;  // 0 - 180: where the arm pushes the switch
};

// User-tunable behaviour. Internal timings stay next to the code that uses them.
namespace Settings {
  // Servo arms. The button id in the API is the position in this list, starting at 1, so add new
  // arms at the end and pair the board again. The ESP32-C3 can drive at most 6 servos.
  // Free pins on the C3 SuperMini: GPIO 0, 1, 3-7, 10, 20, 21. Avoid 2, 8 and 9 (boot pins).
  constexpr ArmConfig ARMS[] = {
    // name, button pin, servo pin, rest angle, press angle
    { "Light 1", 3, 5, 90, 0 },
    { "Light 2", 4, 6, 0, 130 },
  };
  constexpr size_t ARM_COUNT = sizeof(ARMS) / sizeof(ARMS[0]);
  static_assert(ARM_COUNT >= 1 && ARM_COUNT <= 6, "a switch board has 1 - 6 arms");

  // Defaults only: the live values are edited through PUT /api/settings and saved in flash.
  constexpr const char* DEVICE_NAME = "Light switch";
  constexpr const char* TIME_ZONE   = "Asia/Ho_Chi_Minh";  // IANA name, only reported to the app

  constexpr const char* NTP_SERVER       = "pool.ntp.org";
  constexpr const char* DEVICE_TYPE      = "switch";  // API / mDNS device type
  constexpr const char* FIRMWARE_VERSION = "0.1.0";
  constexpr int         API_VERSION      = 1;
  constexpr uint16_t    API_PORT         = 80;        // HTTP and WebSocket; the backend expects 80
}
