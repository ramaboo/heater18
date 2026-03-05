#include "RelayController.h"

RelayController::RelayController(uint8_t pin) : _pin(pin) {}

void RelayController::begin() {
  pinMode(_pin, OUTPUT);
  off();
}

void RelayController::on() { digitalWrite(_pin, HIGH); }

void RelayController::off() { digitalWrite(_pin, LOW); }
