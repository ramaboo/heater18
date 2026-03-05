#include "WiFiController.h"

#include "Config.h"

WiFiController::WiFiController() : _wifiConnected(false) {}

void WiFiController::begin(const char* ssid, const char* password) { connectToWiFi(ssid, password); }

void WiFiController::update() {
  // Placeholder for WiFi updates if needed in the future
}

void WiFiController::stop() {
  WiFi.disconnect(true);
  _wifiConnected = false;
}

bool WiFiController::isConnected() const { return _wifiConnected; }

String WiFiController::getLocalIP() { return WiFi.localIP().toString(); }

void WiFiController::connectToWiFi(const char* ssid, const char* password) {
  Serial.print(F("WiFi: Connecting to "));
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);

  uint32_t startTime = millis();
  const uint32_t timeoutMs = WIFI_TIMEOUT;

  while (WiFi.status() != WL_CONNECTED && millis() - startTime < timeoutMs) {
    delay(2000);
    Serial.print(F("WiFi: "));
    Serial.println(getWiFiStatusString(WiFi.status()));
  }

  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    _wifiConnected = true;
    Serial.println(F("WiFi: Connected"));
    Serial.print(F("IP: "));
    Serial.println(WiFi.localIP());
  } else {
    _wifiConnected = false;
    Serial.println(F("WiFi: Failed to Connect"));
  }
}

String WiFiController::getWiFiStatusString(int status) {
  switch (status) {
    case WL_IDLE_STATUS:
      return F("WL_IDLE_STATUS");
    case WL_NO_SSID_AVAIL:
      return F("WL_NO_SSID_AVAIL");
    case WL_SCAN_COMPLETED:
      return F("WL_SCAN_COMPLETED");
    case WL_CONNECTED:
      return F("WL_CONNECTED");
    case WL_CONNECT_FAILED:
      return F("WL_CONNECT_FAILED");
    case WL_CONNECTION_LOST:
      return F("WL_CONNECTION_LOST");
    case WL_DISCONNECTED:
      return F("WL_DISCONNECTED");
    default:
      return F("UNKNOWN_STATUS");
  }
}
