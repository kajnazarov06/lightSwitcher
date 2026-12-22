#pragma once
#include "../core/IComponent.h"

// Off = fine, fast blink = waiting for pairing, short flash = no WiFi. The LED is lit at LOW.
class StatusLed : public IComponent {
public:
  enum class Mode : uint8_t { Off, Pairing, NoWifi };

  explicit StatusLed(uint8_t pin) : _pin(pin) {}

  bool begin() override {
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, HIGH);
    return true;
  }
  const char* name() const override { return "LED"; }

  // Call every loop().
  void show(Mode mode) {
    bool lit = false;
    if (mode == Mode::Pairing) lit = millis() % 300 < 150;
    if (mode == Mode::NoWifi)  lit = millis() % 2000 < 100;
    digitalWrite(_pin, lit ? LOW : HIGH);
  }

private:
  uint8_t _pin;
};
