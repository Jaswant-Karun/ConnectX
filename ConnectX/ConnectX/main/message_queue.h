#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <Arduino.h>

#define MAX_MESSAGES 20

struct Message {
  String sender;
  String receiver;
  String message;
};

void storeMessage(String sender, String receiver, String message);
String getMessages();

#endif