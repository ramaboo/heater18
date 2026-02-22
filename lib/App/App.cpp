#include "App.h"

#include "Config.h"
#include "Event.h"
#include "LedController.h"
#include "SensorController.h"

App::App(LedController* ledController, SensorController* sensorController)
    : _ledController(ledController), _sensorController(sensorController), _webServerController(nullptr) {}

void App::begin() {
  Serial.begin(115200);
  Serial.println(F("App: Initializing"));

  _sensorController->begin();

  _webServerController = new WebServerController(WEB_SERVER_PORT, _sensorController);
  _webServerController->begin(WIFI_SSID.c_str(), WIFI_PASSWORD.c_str());

  _ledController->setGreen();

  Serial.println(F("App: Started"));
}

void App::update() {
  processEvents();
  _sensorController->update();

  // Handle web server requests
  if (_webServerController) {
    _webServerController->update();
  }
}

void App::processEvents() {
  Event event;
  while (EventQueue::poll(event)) {
    switch (event.type) {
      case EventType::None:
        Serial.println(F("EV: None"));
        break;

      default:
        Serial.println(F("EV: Unknown Event"));
        break;
    }
  }
}
