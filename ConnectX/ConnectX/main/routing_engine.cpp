#include "routing_engine.h"
#include "packet_manager.h"
#include "user_manager.h"
#include "message_queue.h"
#include "neighbor_manager.h"

#include <HTTPClient.h>
#include <WiFi.h>

void forwardPacket(String packet);

#define MAX_SEEN 50

String seenMessages[MAX_SEEN];
int seenCount = 0;


/* -------------------------------------
   Duplicate Packet Check
------------------------------------- */

bool isDuplicate(String key) {

  for (int i = 0; i < seenCount; i++) {

    if (seenMessages[i] == key) {
      return true;
    }

  }

  return false;
}


/* -------------------------------------
   Store Seen Packet
------------------------------------- */

void storeSeen(String key) {

  if (seenCount < MAX_SEEN) {

    seenMessages[seenCount] = key;
    seenCount++;

  }

}


/* -------------------------------------
   Deliver Message To Local User
------------------------------------- */

void deliverToLocal(Packet p) {

  Serial.println("Delivering message to local user");

  storeMessage(p.sender, p.receiver, p.message);

  // Send ACK back to sender
  String ack = buildAck(p.sender, p.msgID);

  forwardPacket(ack);
}


/* -------------------------------------
   Handle ACK Packet
------------------------------------- */

void handleAck(Packet p) {

  Serial.println("ACK received");

  Serial.print("Message ID: ");
  Serial.println(p.msgID);

}


/* -------------------------------------
   Forward Packet To Neighbor Nodes
------------------------------------- */

void forwardPacket(String packet) {

  Packet p = parsePacket(packet);

  // delay(random(20,100));

  if (p.type == "MSG") {

    p.ttl--;

    if (p.ttl <= 0) {

      Serial.println("Packet dropped (TTL expired)");
      return;

    }

    p.path = p.path + "->" + nodeID;

    packet =
        "MSG|" +
        p.sender + "|" +
        p.receiver + "|" +
        String(p.msgID) + "|" +
        p.nodeID + "|" +
        p.message + "|" +
        String(p.ttl) + "|" +
        p.path;
  }

  Serial.println("Forwarding packet:");
  Serial.println(packet);

  int count = getNeighborCount();

  for (int i = 0; i < count; i++) {

    Neighbor n = getNeighbor(i);

    String url = "http://" + n.ip + "/receivePacket";

    HTTPClient http;

    http.begin(url);

    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    String body = "packet=" + packet;

    int response = http.POST(body);

    Serial.print("Sent to ");
    Serial.print(n.nodeID);
    Serial.print(" Response: ");
    Serial.println(response);

    http.end();

  }

}


/* -------------------------------------
   Main Packet Processor
------------------------------------- */

void processPacket(String packet) {

  Packet p = parsePacket(packet);

  String key = p.nodeID + "_" + String(p.msgID);

  if (isDuplicate(key)) {

    Serial.println("Duplicate packet ignored");
    return;

  }

  storeSeen(key);


  if (p.type == "ACK") {

    handleAck(p);
    return;

  }


  if (isUserLocal(p.receiver)) {

    deliverToLocal(p);

  } else {

    forwardPacket(packet);

  }

}