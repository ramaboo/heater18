#pragma once

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>

#include "SensorController.h"

class WebServerController {
 public:
  WebServerController(uint16_t port, SensorController* sensorController);

  void begin(const char* ssid, const char* password);
  void update();
  void stop();

  bool isConnected() const;
  String getLocalIP();

 private:
  void handleRoot();
  void handleSensorData();
  void handleNotFound();
  void connectToWiFi(const char* ssid, const char* password);
  String getWiFiStatusString(int status);

  WebServer _server;
  SensorController* _sensorController;
  bool _wifiConnected;
};
