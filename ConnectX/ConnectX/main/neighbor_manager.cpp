#include "neighbor_manager.h"

Neighbor neighbors[MAX_NEIGHBORS];
int neighborCount = 0;

void addNeighbor(String nodeID, String ip) {

  for (int i = 0; i < neighborCount; i++) {
    if (neighbors[i].nodeID == nodeID) {
      return;
    }
  }

  if (neighborCount >= MAX_NEIGHBORS) {
    Serial.println("Neighbor table full");
    return;
  }

  neighbors[neighborCount].nodeID = nodeID;
  neighbors[neighborCount].ip = ip;

  neighborCount++;

  Serial.println("Neighbor added:");
  Serial.println(nodeID);
}

void printNeighbors() {

  Serial.println("Neighbor Table:");

  for (int i = 0; i < neighborCount; i++) {

    Serial.print(neighbors[i].nodeID);
    Serial.print(" - ");
    Serial.println(neighbors[i].ip);

  }
}

int getNeighborCount() {
  return neighborCount;
}

Neighbor getNeighbor(int index) {
  return neighbors[index];
}