#ifndef NEIGHBOR_MANAGER_H
#define NEIGHBOR_MANAGER_H

#include <Arduino.h>

#define MAX_NEIGHBORS 10

struct Neighbor {
  String nodeID;
  String ip;
};

void addNeighbor(String nodeID, String ip);
void printNeighbors();

int getNeighborCount();
Neighbor getNeighbor(int index);

#endif