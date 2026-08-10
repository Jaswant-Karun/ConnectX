#ifndef PACKET_MANAGER_H
#define PACKET_MANAGER_H

#include <Arduino.h>

extern String nodeID;

struct Packet {

  String type;
  String sender;
  String receiver;
  int msgID;
  String nodeID;
  String message;
  int ttl;
  String path;

};

String buildPacket(String sender, String receiver, String message);
String buildAck(String receiver, int msgID);
Packet parsePacket(String packet);

#endif