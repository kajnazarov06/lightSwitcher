#include "Button.h"

namespace {
  constexpr unsigned long DEBOUNCE_MS = 30;
}

bool Button::begin() {
  pinMode(_pin, INPUT_PULLUP);
  delayMicroseconds(50);  // let the pull-up charge the wire before the first read
  _lastRaw = _down = (digitalRead(_pin) == LOW);  // a button already held at boot is not a press
  _lastChangeMs = millis();
  return true;
}

bool Button::pressed() {
  const unsigned long now = millis();
  const bool raw = (digitalRead(_pin) == LOW);

  if (raw != _lastRaw) {
    _lastRaw = raw;
    _lastChangeMs = now;
  }
  if (raw == _down || now - _lastChangeMs < DEBOUNCE_MS) return false;

  _down = raw;
  return _down;
}
