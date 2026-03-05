#include "ButtonController.h"

#include <Arduino.h>

#include "Config.h"
#include "Event.h"

ButtonController::ButtonController(uint8_t onPin, uint8_t offPin) : _onButton(onPin), _offButton(offPin) {}

void ButtonController::begin() {
  pinMode(_onButton.getPin(), INPUT_PULLUP);
  pinMode(_offButton.getPin(), INPUT_PULLUP);

  ButtonConfig* buttonConfig = ButtonConfig::getSystemButtonConfig();
  buttonConfig->setEventHandler(handleEvent);
}

void ButtonController::update() {
  _onButton.check();
  _offButton.check();
}

void ButtonController::handleEvent(AceButton* button, uint8_t eventType, uint8_t buttonState) {
  switch (eventType) {
    case AceButton::kEventPressed:
      switch (button->getPin()) {
        case BUTTON_ON_PIN:
          EventQueue::post(Event{EventType::OnPressed, 0});
          break;
        case BUTTON_OFF_PIN:
          EventQueue::post(Event{EventType::OffPressed, 0});
          break;
      }
      break;
    case AceButton::kEventReleased:
      switch (button->getPin()) {
        case BUTTON_ON_PIN:
          EventQueue::post(Event{EventType::OnReleased, 0});
          break;
        case BUTTON_OFF_PIN:
          EventQueue::post(Event{EventType::OffReleased, 0});
          break;
      }
      break;
  }
}
