#include "discovery_manager.h"
#include "neighbor_manager.h"
#include <WiFiUdp.h>

WiFiUDP udp;

const int DISCOVERY_PORT = 5000;

void startDiscovery() {
  udp.begin(DISCOVERY_PORT);
}

void sendDiscovery() {

  String message = "NODE_DISCOVERY:Node01";

  udp.beginPacket("255.255.255.255", DISCOVERY_PORT);
  udp.print(message);
  udp.endPacket();
}

void listenDiscovery() {

  int packetSize = udp.parsePacket();

  if (packetSize) {

    char incomingPacket[255];
    int len = udp.read(incomingPacket, 255);

    if (len > 0) incomingPacket[len] = 0;

    String msg = String(incomingPacket);

    if (msg.startsWith("NODE_DISCOVERY:")) {

      String nodeID = msg.substring(15);

      IPAddress remoteIP = udp.remoteIP();

      addNeighbor(nodeID, remoteIP.toString());

      printNeighbors();
    }

  }
}