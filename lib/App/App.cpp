#include "App.h"

#include "Event.h"
#include "LedController.h"

App::App(LedController* ledController) : _ledController(ledController) {}

void App::begin() {
  Serial.println("App: Initializing");

  Serial.println("App: Started");

  _ledController->setWhite();
}

void App::update() { processEvents(); }

void App::processEvents() {
  Event event;
  while (EventQueue::poll(event)) {
    switch (event.type) {
      case EventType::None:
        Serial.println("EV: None");
        break;

      default:
        Serial.println("EV: Unknown Event");
        break;
    }
  }
}
