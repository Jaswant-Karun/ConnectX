#include <ArduinoJson.h>
#include "wifi_manager.h"
#include "user_manager.h"
#include "packet_manager.h"
#include "routing_engine.h"
#include "message_queue.h"

#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Mesh_Node_02";
const char* password = "12345678";

WebServer server(80);


void handleRoot() {

  String page = "<h2>ESP32 Mesh Node</h2>";
  page += "<p>Node running...</p>";

  server.send(200, "text/html", page);
}


void handleReceivePacket() {

  String packet = server.arg("packet");

  Serial.println("Packet received from another node:");
  Serial.println(packet);

  processPacket(packet);

  server.send(200, "text/plain", "Packet received");
}


void handleLogin() {

  String body = server.arg("plain");

  StaticJsonDocument<200> doc;

  DeserializationError error = deserializeJson(doc, body);

  if (error) {
    server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
    return;
  }

  String phone = doc["phone"];
  String username = doc["username"];

  addUser(phone, username);

  StaticJsonDocument<100> response;

  response["status"] = "ok";
  response["node"] = "Node01";

  String output;
  serializeJson(response, output);

  server.send(200, "application/json", output);
}


void handleSend() {

  String body = server.arg("plain");

  StaticJsonDocument<256> doc;

  DeserializationError error = deserializeJson(doc, body);

  if (error) {
    server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
    return;
  }

  String sender = doc["sender"];
  String receiver = doc["receiver"];
  String message = doc["message"];

  String packet = buildPacket(sender, receiver, message);

  Serial.println("Packet Created:");
  Serial.println(packet);

  processPacket(packet);

  StaticJsonDocument<100> response;

  response["status"] = "sent";

  String output;
  serializeJson(response, output);

  server.send(200, "application/json", output);
}


void handleMessages() {

  String phone = server.arg("phone");

  String messages = getMessages();

  StaticJsonDocument<256> doc;

  doc["messages"] = messages;

  String output;
  serializeJson(doc, output);

  server.send(200, "application/json", output);
}


// void startWiFi() {

//   WiFi.softAP(ssid, password);

//   Serial.println("WiFi Started");
//   Serial.println(WiFi.softAPIP());
// }

void startWiFi() {

  const char* meshSSID = "MeshTest";
  const char* meshPassword = "12345678";

  WiFi.mode(WIFI_AP_STA);

  // connect to mesh network
  WiFi.begin(meshSSID, meshPassword);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to Mesh Network");
  Serial.print("STA IP: ");
  Serial.println(WiFi.localIP());

  // create hotspot for phones
  WiFi.softAP(ssid, password);

  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
}


void startServer() {

  server.on("/", HTTP_GET, handleRoot);
  server.on("/login", HTTP_POST, handleLogin);
  server.on("/send", HTTP_POST, handleSend);
  server.on("/messages", HTTP_GET, handleMessages);
  server.on("/receivePacket", HTTP_POST, handleReceivePacket);

  server.begin();

  Serial.println("HTTP Server Started");
}


void handleClients() {

  server.handleClient();
}