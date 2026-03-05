#include "SensorController.h"

SensorController::SensorController(uint8_t pin, uint8_t dhtType)
    : dht(pin, dhtType), lastTemperature(0), lastHumidity(0), lastReadingValid(false), lastReadingTime(0) {}

void SensorController::begin() {
  dht.begin();

  // Get sensor details to determine minimum delay
  sensor_t sensor;
  dht.temperature().getSensor(&sensor);

  Serial.println(F("Sensor: Initialized"));
}

SensorReading SensorController::read() {
  SensorReading reading;
  reading.isValid = true;

  // Read temperature
  sensors_event_t event;
  dht.temperature().getEvent(&event);

  if (isnan(event.temperature)) {
    reading.isValid = false;
    reading.temperature = lastTemperature;

  } else {
    lastTemperature = event.temperature;
    reading.temperature = event.temperature;
  }

  // Read humidity
  dht.humidity().getEvent(&event);

  if (isnan(event.relative_humidity)) {
    reading.isValid = false;
    reading.humidity = lastHumidity;

  } else {
    lastHumidity = event.relative_humidity;
    reading.humidity = event.relative_humidity;
  }

  lastReadingValid = reading.isValid;
  return reading;
}

void SensorController::update() {
  unsigned long currentTime = millis();

  // Only read sensor if minimum delay has passed (non-blocking)
  if (currentTime - lastReadingTime >= delayMS) {
    lastReadingTime = currentTime;
    SensorReading reading = read();
    // printReading(reading);
  }
}

void SensorController::printReading(SensorReading reading) {
  if (reading.isValid) {
    Serial.print(F("Temp: "));
    Serial.print(reading.temperature);
    Serial.println(F("°C"));

    Serial.print(F("Humidity: "));
    Serial.print(reading.humidity);
    Serial.println(F("%"));
  } else {
    Serial.println(F("Sensor: Read Error"));
  }
}

float SensorController::getTemperature() { return lastTemperature; }

float SensorController::getHumidity() { return lastHumidity; }
