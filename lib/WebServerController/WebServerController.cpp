#include "WebServerController.h"

#include <ArduinoJson.h>

WebServerController::WebServerController(uint16_t port, SensorController* sensorController)
    : _server(port), _sensorController(sensorController), _wifiConnected(false) {}

void WebServerController::begin(const char* ssid, const char* password) {
  connectToWiFi(ssid, password);

  _server.on("/", HTTP_GET, [this]() { handleRoot(); });
  _server.on("/api/sensor", HTTP_GET, [this]() { handleSensorData(); });
  _server.onNotFound([this]() { handleNotFound(); });

  _server.begin();
  Serial.println(F("Web Server: Started"));
}

void WebServerController::update() {
  if (_wifiConnected) {
    _server.handleClient();
  }
}

void WebServerController::stop() {
  _server.stop();
  WiFi.disconnect(true);
  _wifiConnected = false;
}

bool WebServerController::isConnected() const { return _wifiConnected; }

String WebServerController::getLocalIP() { return WiFi.localIP().toString(); }

void WebServerController::connectToWiFi(const char* ssid, const char* password) {
  Serial.print(F("WiFi: Connecting to "));
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);

  uint32_t startTime = millis();
  const uint32_t timeoutMs = 20000;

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

void WebServerController::handleRoot() {
  String html = R"(
    <!DOCTYPE html>
    <html>
    <head>
      <title>Heater18 API</title>
      <style>
        body { font-family: Arial; margin: 20px; }
        h1 { color: #333; }
        .endpoint { background: #f0f0f0; padding: 10px; margin: 10px 0; border-radius: 5px; }
      </style>
    </head>
    <body>
      <h1>Heater18 API</h1>
      <p>Welcome to the Heater18 API</p>
      <h2>Available Endpoints:</h2>
      <div class="endpoint">
        <strong>GET /api/sensor</strong><br>
        Returns current sensor readings (temperature and humidity) in JSON format
      </div>
    </body>
    </html>
  )";

  _server.send(200, "text/html", html);
}

void WebServerController::handleSensorData() {
  if (!_sensorController) {
    _server.send(500, "application/json", "{\"error\":\"Sensor controller not available\"}");
    return;
  }

  SensorReading reading = _sensorController->read();

  // Create JSON document
  JsonDocument doc;
  doc["temperature"] = reading.temperature;
  doc["humidity"] = reading.humidity;
  doc["valid"] = reading.isValid;
  doc["timestamp"] = millis();

  // Serialize to string
  String response;
  serializeJson(doc, response);

  _server.send(200, "application/json", response);
}

void WebServerController::handleNotFound() { _server.send(404, "application/json", "{\"error\":\"Endpoint not found\"}"); }

String WebServerController::getWiFiStatusString(int status) {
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
