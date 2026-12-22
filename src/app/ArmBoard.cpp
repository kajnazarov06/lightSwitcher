#include "ArmBoard.h"
#include "../config/Settings.h"

ArmBoard::ArmBoard() {
  _units.reserve(Settings::ARM_COUNT);
  for (const ArmConfig& config : Settings::ARMS) {
    _units.push_back({ Button(config.buttonPin), ServoArm(config.servoPin, config.restAngle, config.pressAngle) });
  }
}

bool ArmBoard::begin() {
  bool ok = true;
  for (ArmUnit& unit : _units) {
    unit.button.begin();
    if (!unit.arm.begin()) ok = false;
  }
  return ok;
}

void ArmBoard::poll() {
  for (size_t i = 0; i < _units.size(); i++) {
    if (_units[i].button.pressed()) press(i + 1);
  }

  std::lock_guard<std::mutex> lock(_mutex);
  for (ArmUnit& unit : _units) unit.arm.poll();
}

bool ArmBoard::press(uint32_t id) {
  if (id < 1 || id > _units.size()) return false;
  {
    std::lock_guard<std::mutex> lock(_mutex);
    _units[id - 1].arm.press();
  }
  Serial.printf("[ARM] %lu pressed\n", (unsigned long)id);
  return true;
}
