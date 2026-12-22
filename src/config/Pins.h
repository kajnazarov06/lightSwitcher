#pragma once
#include <Arduino.h>

// Single source of truth for ESP32-C3 SuperMini wiring. The arms' own pins are in Settings.h (ARMS).
namespace Pins {
  constexpr uint8_t SETUP_BUTTON = 9;  // BOOT button on the board
  constexpr uint8_t STATUS_LED   = 8;  // blue LED on the board, lit at LOW
}
