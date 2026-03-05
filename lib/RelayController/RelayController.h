#pragma once

#include <Arduino.h>

class RelayController {
 public:
  explicit RelayController(uint8_t pin);

  void begin();

  void on();
  void off();

 private:
  uint8_t _pin;
};
