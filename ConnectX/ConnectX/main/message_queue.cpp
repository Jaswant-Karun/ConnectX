#include "message_queue.h"

Message messageQueue[MAX_MESSAGES];
int messageCount = 0;

void storeMessage(String sender, String receiver, String message) {

  if (messageCount >= MAX_MESSAGES) {
    Serial.println("Message queue full");
    return;
  }

  messageQueue[messageCount].sender = sender;
  messageQueue[messageCount].receiver = receiver;
  messageQueue[messageCount].message = message;

  messageCount++;

  Serial.println("Message stored");
}

String getMessages() {

  String result = "";

  for (int i = 0; i < messageCount; i++) {

    result += messageQueue[i].sender;
    result += ": ";
    result += messageQueue[i].message;
    result += "\n";

  }

  return result;
}