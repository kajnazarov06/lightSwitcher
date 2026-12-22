#pragma once
#include "../core/IComponent.h"

// Debounced momentary push button wired between a GPIO and GND (internal pull-up).
class Button : public IComponent {
public:
  explicit Button(uint8_t pin) : _pin(pin) {}

  bool begin() override;
  const char* name() const override { return "Button"; }

  // Call every loop(). True once per press, as soon as the button goes down.
  bool pressed();

private:
  uint8_t       _pin;
  bool          _lastRaw      = false;
  bool          _down         = false;  // debounced
  unsigned long _lastChangeMs = 0;
};
