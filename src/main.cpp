#include <Arduino.h>

#include "App.h"
#include "Config.h"
#include "LedController.h"

LedController ledController(LED_PIN);

static App app(&ledController);

void setup() {
  Serial.begin(115200);
  app.begin();
}

void loop() { app.update(); }
