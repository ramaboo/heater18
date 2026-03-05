#include "WebServerController.h"

#include <ArduinoJson.h>

WebServerController::WebServerController(uint16_t port, SensorController* sensorController, WiFiController* wifiController)
    : _server(port), _sensorController(sensorController), _wifiController(wifiController) {}

void WebServerController::begin() {
  _server.on("/", HTTP_GET, [this]() { handleRoot(); });
  _server.on("/api/sensors", HTTP_GET, [this]() { handleSensorData(); });
  _server.on("/api/data", HTTP_POST, [this]() { handlePostData(); });
  _server.onNotFound([this]() { handleNotFound(); });

  _server.begin();
  Serial.println(F("Web Server: Started"));
}

void WebServerController::update() {
  if (_wifiController && _wifiController->isConnected()) {
    _server.handleClient();
  }
}

void WebServerController::stop() {
  _server.stop();
  if (_wifiController) {
    _wifiController->stop();
  }
}

bool WebServerController::isConnected() const { return _wifiController && _wifiController->isConnected(); }

String WebServerController::getLocalIP() { return _wifiController ? _wifiController->getLocalIP() : ""; }

void WebServerController::handleRoot() { _server.send(200, "application/json", "{\"error\":\"Endpoint not implemented\"}"); }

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

void WebServerController::handlePostData() {
  if (_server.method() != HTTP_POST) {
    _server.send(405, "application/json", "{\"error\":\"Method not allowed\"}");
    return;
  }

  if (_server.hasHeader("Content-Type") && _server.header("Content-Type") != "application/json") {
    _server.send(400, "application/json", "{\"error\":\"Content-Type must be application/json\"}");
    return;
  }

  // Parse incoming JSON
  String body = _server.arg("plain");
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, body);

  if (error) {
    _server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
    return;
  }

  // Create response JSON document
  JsonDocument response;
  response["status"] = "success";
  response["received"] = doc;
  response["timestamp"] = millis();

  // Serialize response
  String responseStr;
  serializeJson(response, responseStr);

  _server.send(200, "application/json", responseStr);
}

void WebServerController::handleNotFound() { _server.send(404, "application/json", "{\"error\":\"Endpoint not found\"}"); }
