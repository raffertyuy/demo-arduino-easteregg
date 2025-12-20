#ifndef BUTTON_CONTROL_H
#define BUTTON_CONTROL_H

#include <Arduino.h>
#include "Config.h"

class ButtonControl {
private:
  int buttonPin;
  int lastButtonState;
  int buttonState;
  unsigned long lastDebounceTime;
  unsigned long lastPressTime;
  int buttonPressCount;
  bool easterEggActive;

  bool checkEasterEggTrigger(int count);

public:
  ButtonControl(int buttonPin);
  void begin();
  bool checkPress();
  void checkTimeout();
  bool isEasterEggActive();
  int getPressCount();
  void resetEasterEgg();
};

#endif
