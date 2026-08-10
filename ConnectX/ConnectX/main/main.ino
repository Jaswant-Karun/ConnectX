#include "wifi_manager.h"
#include "discovery_manager.h"

void setup() {

  Serial.begin(115200);
  delay(2000);

  startWiFi();
  startServer();

  startDiscovery();
}

void loop() {

  handleClients();

  sendDiscovery();
  listenDiscovery();

  delay(2000);
}