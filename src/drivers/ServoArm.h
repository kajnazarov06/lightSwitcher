#pragma once
#include "../core/IComponent.h"

// Hobby servo with an arm that pushes a switch: moves to its press angle, then back to rest.
// The servo is only powered by a signal while it moves: no buzzing, less power.
class ServoArm : public IComponent {
public:
  ServoArm(uint8_t pin, uint8_t restAngle, uint8_t pressAngle)
    : _pin(pin), _restAngle(restAngle), _pressAngle(pressAngle) {}

  bool begin() override;  // starts moving to the rest angle
  const char* name() const override { return "Arm"; }

  void press();  // starts a push; during a move, one more push follows after it
  void poll();   // runs the move; call every loop()

private:
  enum class Phase : uint8_t { Idle, Pressing, Returning };

  bool moveTo(uint8_t angle, Phase phase);

  uint8_t       _pin;
  uint8_t       _restAngle;
  uint8_t       _pressAngle;
  Phase         _phase          = Phase::Idle;
  bool          _pressRequested = false;
  unsigned long _phaseStartMs   = 0;
};
