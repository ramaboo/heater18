#pragma once

#include <Arduino.h>
#include <WiFi.h>

class WiFiController {
 public:
  WiFiController();

  void begin(const char* ssid, const char* password);
  void update();
  void stop();

  bool isConnected() const;
  String getLocalIP();

 private:
  void connectToWiFi(const char* ssid, const char* password);
  String getWiFiStatusString(int status);

  bool _wifiConnected;
};
