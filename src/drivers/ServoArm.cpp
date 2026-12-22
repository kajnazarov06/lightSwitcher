#include "ServoArm.h"

namespace {
  constexpr unsigned long MOVE_MS = 400;  // time the arm gets to reach an angle

  constexpr uint32_t PWM_FREQUENCY_HZ    = 50;
  constexpr uint8_t  PWM_RESOLUTION_BITS = 14;  // the most the ESP32-C3 supports
  constexpr uint32_t PWM_PERIOD_US       = 1000000 / PWM_FREQUENCY_HZ;

  // Same pulse range as the Arduino Servo library, so angles mean the same here.
  constexpr uint32_t MIN_PULSE_US = 544;   // 0 degrees
  constexpr uint32_t MAX_PULSE_US = 2400;  // 180 degrees

  uint32_t dutyFor(uint8_t angle) {
    const uint32_t pulseUs = MIN_PULSE_US + (MAX_PULSE_US - MIN_PULSE_US) * angle / 180;
    return (pulseUs << PWM_RESOLUTION_BITS) / PWM_PERIOD_US;
  }
}

bool ServoArm::begin() {
  return moveTo(_restAngle, Phase::Returning);
}

void ServoArm::press() {
  _pressRequested = true;
}

void ServoArm::poll() {
  if (_phase != Phase::Idle) {
    if (millis() - _phaseStartMs < MOVE_MS) return;

    if (_phase == Phase::Pressing) {
      moveTo(_restAngle, Phase::Returning);
      return;
    }
    ledcDetach(_pin);
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, LOW);  // keep the signal wire quiet
    _phase = Phase::Idle;
  }

  if (_pressRequested) {
    _pressRequested = false;
    moveTo(_pressAngle, Phase::Pressing);
  }
}

bool ServoArm::moveTo(uint8_t angle, Phase phase) {
  if (_phase == Phase::Idle && !ledcAttach(_pin, PWM_FREQUENCY_HZ, PWM_RESOLUTION_BITS)) {
    Serial.printf("[ARM] no PWM on GPIO %u\n", _pin);
    return false;
  }
  ledcWrite(_pin, dutyFor(angle));
  _phase = phase;
  _phaseStartMs = millis();
  return true;
}
