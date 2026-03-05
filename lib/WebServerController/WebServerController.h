#pragma once

#include <Arduino.h>
#include <WebServer.h>

#include "SensorController.h"
#include "WiFiController.h"

class WebServerController {
 public:
  WebServerController(uint16_t port, SensorController* sensorController, WiFiController* wifiController);

  void begin();
  void update();
  void stop();

  bool isConnected() const;
  String getLocalIP();

 private:
  void handleRoot();
  void handleSensorData();
  void handlePostData();
  void handleNotFound();

  WebServer _server;
  SensorController* _sensorController;
  WiFiController* _wifiController;
};
