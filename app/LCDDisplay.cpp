#include "LCDDisplay.h"
#include <Arduino.h>
#include <Wire.h>

LCDDisplay::LCDDisplay() : lcd(LCD_I2C_ADDRESS, LCD_COLS, LCD_ROWS), currentState(STATE_DEFAULT), stateChangeTime(0) {}

void LCDDisplay::begin() {
  lcd.init();
  lcd.backlight();
  updateDisplay();
}

void LCDDisplay::setState(DisplayState newState) {
  if (currentState != newState) {
    currentState = newState;
    stateChangeTime = millis();
    updateDisplay();
  }
}

DisplayState LCDDisplay::getState() {
  return currentState;
}

void LCDDisplay::updateDisplay() {
  switch (currentState) {
    case STATE_DEFAULT:
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Hello Tobi from");
      lcd.setCursor(0, 1);
      lcd.print("Super Cool A-PE.");
      break;
      
    case STATE_NOISY:
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Shhh!!! Tobi!");
      lcd.setCursor(0, 1);
      lcd.print("It's SO NOISY!!!");
      break;
      
    case STATE_QUIET_AGAIN:
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("WHEW! It's");
      lcd.setCursor(0, 1);
      lcd.print("Quiet again...");
      break;
  }
}

LiquidCrystal_I2C& LCDDisplay::getLCD() {
  return lcd;
}

void LCDDisplay::updateStateMachine() {
  unsigned long currentTime = millis();
  
  switch (currentState) {
    case STATE_NOISY:
      if (currentTime - stateChangeTime >= LCD_STATE_DURATION) {
        setState(STATE_QUIET_AGAIN);
      }
      break;
      
    case STATE_QUIET_AGAIN:
      if (currentTime - stateChangeTime >= LCD_STATE_DURATION) {
        setState(STATE_DEFAULT);
        stateChangeTime = 0;
      }
      break;
      
    case STATE_DEFAULT:
      // Stay in default state, waiting for sound detection
      break;
  }
}
