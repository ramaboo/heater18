#pragma once
#include <stdint.h>

#include "ButtonController.h"
#include "LedController.h"
#include "RelayController.h"
#include "SensorController.h"
#include "Types.h"
#include "WebServerController.h"
#include "WiFiController.h"

class App {
 public:
  App(ButtonController* buttonController, LedController* ledController, RelayController* relayController, SensorController* sensorController);

  void begin();
  void update();

 private:
  void processEvents();

  ButtonController* _buttonController;
  LedController* _ledController;
  SensorController* _sensorController;
  RelayController* _relayController;
  WiFiController* _wifiController;
  WebServerController* _webServerController;
};
