#pragma once
#include <mutex>
#include <vector>
#include "../core/IComponent.h"
#include "../drivers/Button.h"
#include "../drivers/ServoArm.h"

// The board's servo arms: each one pushes a light switch when its wall button or the API asks.
// Works without WiFi. The board doesn't know whether a light is on.
//
// press() is called from loop() and from the web server task, hence the mutex.
class ArmBoard : public IComponent {
public:
  ArmBoard();

  bool begin() override;
  const char* name() const override { return "Arms"; }

  void poll();  // reads the wall buttons and moves the arms; call every loop()

  // Makes arm `id` (1 ... ARM_COUNT) push its switch, without waiting for the move.
  // False when there is no such arm.
  bool press(uint32_t id);

private:
  struct ArmUnit {
    Button   button;
    ServoArm arm;
  };

  std::vector<ArmUnit> _units;
  std::mutex           _mutex;
};
