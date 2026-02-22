#pragma once

#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

#include "Types.h"

class SensorController {
 public:
  SensorController(uint8_t pin, uint8_t dhtType);

  void begin();
  void update();
  SensorReading read();

  float getTemperature();
  float getHumidity();
  void printReading(SensorReading reading);

 private:
  DHT_Unified dht;

  constexpr static uint32_t delayMS = 2000;

  float lastTemperature;
  float lastHumidity;
  bool lastReadingValid;
  unsigned long lastReadingTime;
};
