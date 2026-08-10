#include "user_manager.h"

User users[MAX_USERS];
int userCount = 0;

void addUser(String phone, String username) {

  if (userCount >= MAX_USERS) {
    Serial.println("User limit reached");
    return;
  }

  users[userCount].phone = phone;
  users[userCount].username = username;
  userCount++;

  Serial.println("User added:");
  Serial.println(phone);
}

bool isUserLocal(String phone) {

  for (int i = 0; i < userCount; i++) {
    if (users[i].phone == phone) {
      return true;
    }
  }

  return false;
}

void removeUser(String phone) {

  for (int i = 0; i < userCount; i++) {

    if (users[i].phone == phone) {

      for (int j = i; j < userCount - 1; j++) {
        users[j] = users[j + 1];
      }

      userCount--;
      Serial.println("User removed");
      return;
    }
  }
}

void printUsers() {

  Serial.println("Connected Users:");

  for (int i = 0; i < userCount; i++) {
    Serial.print(users[i].phone);
    Serial.print(" - ");
    Serial.println(users[i].username);
  }
}