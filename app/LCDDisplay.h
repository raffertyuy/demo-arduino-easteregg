#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <LiquidCrystal_I2C.h>
#include "Config.h"

// State machine for LCD display
enum DisplayState {
  STATE_DEFAULT,      // "Hello Tobi from" / "Super Cool A-PE"
  STATE_NOISY,        // "Oh no Tobi," / "It's SO NOISY!!!"
  STATE_QUIET_AGAIN   // "Whew! It's" / "Quiet again..."
};

class LCDDisplay {
private:
  LiquidCrystal_I2C lcd;
  DisplayState currentState;
  unsigned long stateChangeTime;

public:
  LCDDisplay();
  void begin();
  void setState(DisplayState newState);
  DisplayState getState();
  void updateStateMachine();
  void updateDisplay();
  LiquidCrystal_I2C& getLCD();
};

#endif
