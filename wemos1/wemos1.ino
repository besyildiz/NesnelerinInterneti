#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "asd";
const char* password = "12345...,";

ESP8266WebServer server(80);

void handleRoot() {
  server.send(200, "text/plain; charset=utf-8", "Wemos D1 Mini bagli!");
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nIP: " + WiFi.localIP().toString());
  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
}