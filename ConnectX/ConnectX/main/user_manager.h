#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <Arduino.h>

#define MAX_USERS 5

struct User {
  String phone;
  String username;
};

void addUser(String phone, String username);
bool isUserLocal(String phone);
void removeUser(String phone);
void printUsers();

#endif