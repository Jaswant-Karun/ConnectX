#include "packet_manager.h"

String nodeID = "Node01";
int msgCounter = 0;


/* -------------------------------------------------------
   Build Normal Message Packet
------------------------------------------------------- */

String buildPacket(String sender, String receiver, String message) {

  msgCounter++;

  int ttl = 5;
  String path = nodeID;

  String packet =
      "MSG|" +
      sender + "|" +
      receiver + "|" +
      String(msgCounter) + "|" +
      nodeID + "|" +
      message + "|" +
      String(ttl) + "|" +
      path;

  return packet;
}


/* -------------------------------------------------------
   Build ACK Packet
------------------------------------------------------- */

String buildAck(String receiver, int msgID) {

  String packet =
      "ACK|" +
      receiver + "|" +
      String(msgID) + "|" +
      nodeID;

  return packet;
}


/* -------------------------------------------------------
   Parse Packet
------------------------------------------------------- */

Packet parsePacket(String packet) {

  Packet p;

  int index1 = packet.indexOf('|');

  p.type = packet.substring(0, index1);


  /* -------------------------
     ACK Packet Parsing
  ------------------------- */

  if (p.type == "ACK") {

    int index2 = packet.indexOf('|', index1 + 1);
    int index3 = packet.indexOf('|', index2 + 1);

    p.receiver = packet.substring(index1 + 1, index2);
    p.msgID = packet.substring(index2 + 1, index3).toInt();
    p.nodeID = packet.substring(index3 + 1);

    return p;
  }


  /* -------------------------
     MSG Packet Parsing
  ------------------------- */

  int index2 = packet.indexOf('|', index1 + 1);
  int index3 = packet.indexOf('|', index2 + 1);
  int index4 = packet.indexOf('|', index3 + 1);
  int index5 = packet.indexOf('|', index4 + 1);
  int index6 = packet.indexOf('|', index5 + 1);
  int index7 = packet.indexOf('|', index6 + 1);

  p.sender = packet.substring(index1 + 1, index2);
  p.receiver = packet.substring(index2 + 1, index3);
  p.msgID = packet.substring(index3 + 1, index4).toInt();
  p.nodeID = packet.substring(index4 + 1, index5);
  p.message = packet.substring(index5 + 1, index6);
  p.ttl = packet.substring(index6 + 1, index7).toInt();
  p.path = packet.substring(index7 + 1);

  return p;
}