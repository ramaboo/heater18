#include "App.h"

#include "ButtonController.h"
#include "Config.h"
#include "Event.h"
#include "LedController.h"
#include "SensorController.h"
#include "WiFiController.h"

App::App(ButtonController* buttonController, LedController* ledController, RelayController* relayController, SensorController* sensorController)
    : _buttonController(buttonController),
      _ledController(ledController),
      _relayController(relayController),
      _sensorController(sensorController),
      _wifiController(nullptr),
      _webServerController(nullptr) {}

void App::begin() {
  Serial.begin(115200);
  Serial.println(F("App: Initializing"));

  _sensorController->begin();
  _buttonController->begin();

  _relayController->begin();

  _wifiController = new WiFiController();
  _wifiController->begin(WIFI_SSID.c_str(), WIFI_PASSWORD.c_str());

  _webServerController = new WebServerController(WEB_SERVER_PORT, _sensorController, _wifiController);
  _webServerController->begin();

  _ledController->setWhite();

  Serial.println(F("App: Started"));
}

void App::update() {
  processEvents();
  _buttonController->update();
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
      case EventType::OnPressed:
        Serial.println(F("EV: On Pressed"));
        if (_relayController) {
          _relayController->on();
          _ledController->setGreen();
        }
        break;
      case EventType::OffPressed:
        Serial.println(F("EV: Off Pressed"));
        if (_relayController) {
          _relayController->off();
          _ledController->setRed();
        }
        break;
      case EventType::OnReleased:
        Serial.println(F("EV: On Released"));
        break;
      case EventType::OffReleased:
        Serial.println(F("EV: Off Released"));
        break;

      default:
        Serial.println(F("EV: Unknown Event"));
        break;
    }
  }
}
