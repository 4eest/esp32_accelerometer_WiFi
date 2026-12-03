#include <Arduino.h>
// WiFi Libraries for access point
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
// src files
#include "serverinterface.h"
#include "data.h"
#include "sensorinterface.h"
#include "webpage.h"  // Include the HTML content for the web page

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.softAP(ssid, password);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
  ws.onEvent(onWsEvent);
  server.addHandler(&ws);
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send(200, "text/html", index_html);
  });
  server.begin();
}

void loop() {
  unsigned long now = millis();

  // 1) Commands: checked every iteration, so there's no added latency
  handleCommands();

  // 2) Sensor: read at a fixed rate, independent of commands
  if (now - lastSample >= SAMPLE_INTERVAL_MS) {
    lastSample = now;
    readSensor();
  }

  // 3) Stream: push the latest reading to the browser at a fixed rate
  if (now - lastSend >= SEND_INTERVAL_MS) {
    lastSend = now;
    sendSensorData();
  }

  ws.cleanupClients();   // frees memory from closed connections
}
