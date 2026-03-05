#include <Arduino.h>

#include "App.h"
#include "ButtonController.h"
#include "Config.h"
#include "LedController.h"
#include "SensorController.h"

ButtonController buttonController(BUTTON_ON_PIN, BUTTON_OFF_PIN);
LedController ledController(LED_PIN);
RelayController relayController(RELAY_PIN);
SensorController sensorController(DHT22_PIN, DHT22_TYPE);

static App app(&buttonController, &ledController, &relayController, &sensorController);

void setup() { app.begin(); }

void loop() { app.update(); }
