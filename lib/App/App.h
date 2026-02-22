#pragma once
#include <stdint.h>

#include "LedController.h"
#include "Types.h"

class App {
 public:
  App(LedController* ledController);

  void begin();
  void update();

 private:
  void processEvents();

  LedController* _ledController;
};
