#ifndef RGB_CONTROL_H
#define RGB_CONTROL_H

#include <Arduino.h>

enum RGBState {
  RGB_GREEN,
  RGB_BLUE,
  RGB_RED
};

class RGBControl {
private:
  int redPin;
  int greenPin;
  int bluePin;
  RGBState currentState;

public:
  RGBControl(int redPin, int greenPin, int bluePin);
  void begin();
  void cycleColor();
  RGBState getCurrentState();
  void update();
};

#endif
