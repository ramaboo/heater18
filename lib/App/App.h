#pragma once
#include <stdint.h>

#include "LedController.h"
#include "SensorController.h"
#include "Types.h"
#include "WebServerController.h"

class App {
 public:
  App(LedController* ledController, SensorController* sensorController);

  void begin();
  void update();

 private:
  void processEvents();

  LedController* _ledController;
  SensorController* _sensorController;
  WebServerController* _webServerController;
};
