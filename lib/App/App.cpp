#include "App.h"

#include "Event.h"
#include "LedController.h"
#include "SensorController.h"

App::App(LedController* ledController, SensorController* sensorController) : _ledController(ledController), _sensorController(sensorController) {}

void App::begin() {
  Serial.begin(115200);
  Serial.println(F("App: Initializing"));

  _sensorController->begin();
  _ledController->setGreen();

  Serial.println(F("App: Started"));
}

void App::update() {
  processEvents();
  _sensorController->update();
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
