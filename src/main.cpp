#include <Arduino.h>

#include "App.h"
#include "Config.h"
#include "LedController.h"
#include "SensorController.h"

LedController ledController(LED_PIN);
SensorController sensorController(DHT22_PIN, DHT22_TYPE);

static App app(&ledController, &sensorController);

void setup() { app.begin(); }

void loop() { app.update(); }
