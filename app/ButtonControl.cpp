#include "ButtonControl.h"
#include <Arduino.h>

ButtonControl::ButtonControl(int buttonPin) 
  : buttonPin(buttonPin), lastButtonState(LOW), buttonState(LOW), 
    lastDebounceTime(0), lastPressTime(0), buttonPressCount(0), 
    easterEggActive(false) {}

void ButtonControl::begin() {
  pinMode(buttonPin, INPUT_PULLUP);
}

bool ButtonControl::checkEasterEggTrigger(int count) {
  return count >= EASTER_EGG_THRESHOLD;
}

bool ButtonControl::checkPress() {
  int reading = digitalRead(buttonPin);
  
  // Check if button state changed (reset debounce timer)
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  bool buttonPressed = false;
  
  // Only update button state if stable for debounce delay
  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    // If the button state has changed after debounce period
    if (reading != buttonState) {
      buttonState = reading;
      
      // Detect button press (transition from HIGH to LOW for INPUT_PULLUP)
      if (buttonState == LOW) {
        unsigned long currentTime = millis();
        
        // Check if last press was within timeout
        if (currentTime - lastPressTime <= EASTER_EGG_TIMEOUT) {
          buttonPressCount++;
        } else {
          // Reset counter if timeout exceeded
          buttonPressCount = 1;
          easterEggActive = false;
        }
        
        lastPressTime = currentTime;
        
        // Check for easter egg triggers
        if (checkEasterEggTrigger(buttonPressCount)) {
          easterEggActive = true;
        }
        
        buttonPressed = true;
      }
    }
  }
  
  lastButtonState = reading;
  return buttonPressed;
}

void ButtonControl::checkTimeout() {
  // Reset counter if no press for more than timeout
  if (buttonPressCount > 0 && (millis() - lastPressTime) > EASTER_EGG_TIMEOUT) {
    buttonPressCount = 0;
    
    if (easterEggActive) {
      easterEggActive = false;
    }
  }
}

bool ButtonControl::isEasterEggActive() {
  return easterEggActive;
}

int ButtonControl::getPressCount() {
  return buttonPressCount;
}

void ButtonControl::resetEasterEgg() {
  easterEggActive = false;
}
