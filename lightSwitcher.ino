#include "src/config/Pins.h"
#include "src/config/Settings.h"
#include "src/config/Secrets.h"
#include "src/drivers/Button.h"
#include "src/drivers/StatusLed.h"
#include "src/app/ArmBoard.h"
#include "src/storage/SettingsStore.h"
#include "src/net/WifiConnection.h"
#include "src/net/DeviceAuth.h"
#include "src/net/Discovery.h"
#include "src/net/api/ApiServer.h"

ArmBoard       arms;
Button         setupButton(Pins::SETUP_BUTTON);
StatusLed      statusLed(Pins::STATUS_LED);
SettingsStore  settingsStore;
DeviceAuth     deviceAuth;
WifiConnection wifi(Secrets::WIFI_SSID, Secrets::WIFI_PASSWORD);
ApiServer      api(deviceAuth, arms, settingsStore, Settings::API_PORT);
Discovery      discovery;

// In start order. Arms first, so they go to rest as early as possible; `api` after `wifi`,
// which starts the network stack.
IComponent* components[] = { &arms, &setupButton, &statusLed, &settingsStore, &deviceAuth, &wifi, &api };

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== Light switcher ===");
  for (IComponent* component : components) {
    const bool ok = component->begin();
    Serial.printf("[INIT] %-8s %s\n", component->name(), ok ? "OK" : "FAILED");
  }
  configTime(0, 0, Settings::NTP_SERVER);  // UTC, in the background
}

void loop() {
  arms.poll();
  if (setupButton.pressed()) deviceAuth.revealCode();

  wifi.poll();
  discovery.poll(wifi.isConnected(), deviceAuth.isPaired());
  api.poll();

  if (deviceAuth.pairingStatus().active) statusLed.show(StatusLed::Mode::Pairing);
  else if (!wifi.isConnected())          statusLed.show(StatusLed::Mode::NoWifi);
  else                                   statusLed.show(StatusLed::Mode::Off);

  delay(2);  // let the other tasks run
}
