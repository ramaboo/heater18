#pragma once
#include <AceButton.h>
using namespace ace_button;

class ButtonController {
 public:
  ButtonController(uint8_t onPin, uint8_t offPin);
  void begin();
  void update();

 private:
  AceButton _onButton;
  AceButton _offButton;

  static void handleEvent(AceButton* button, uint8_t eventType, uint8_t buttonState);
};
