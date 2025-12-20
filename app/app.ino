// Combined LCD and Sound Sensor code
// LCD displays status, sound sensor toggles LED
// Refactored into modular components

#include <Wire.h>
#include "Config.h"
#include "LCDDisplay.h"
#include "SoundSensor.h"
#include "RGBControl.h"
#include "ButtonControl.h"
#include "EasterEgg.h"

// Module instances
LCDDisplay display;
SoundSensor soundSensor(SENSOR_PIN, SENSOR_LED_PIN);
RGBControl rgbControl(RED_LED_PIN, GREEN_LED_PIN, BLUE_LED_PIN);
ButtonControl button(BUTTON_PIN);

void setup() {
  // Initialize all modules
  display.begin();
  soundSensor.begin();
  rgbControl.begin();
  button.begin();
}

void loop() {
  // Check button press first
  if (button.checkPress()) {
    // Cycle RGB LED color
    rgbControl.cycleColor();
    
    // Disable sound sensor when consecutive presses detected
    if (button.getPressCount() >= 2 && soundSensor.isEnabled()) {
      soundSensor.setEnabled(false);
      if (display.getState() != STATE_DEFAULT) {
        display.setState(STATE_DEFAULT);
      }
    }
    
    // Check for easter egg triggers
    if (button.isEasterEggActive()) {
      EasterEgg::display(display.getLCD(), button.getPressCount());
    }
  }
  
  // Check for sound detection
  if (soundSensor.checkForSound() && display.getState() == STATE_DEFAULT) {
    soundSensor.turnOnLED();
    display.setState(STATE_NOISY);
  }
  
  // Update LCD state machine
  DisplayState prevState = display.getState();
  display.updateStateMachine();
  
  // Turn off sensor LED when transitioning from NOISY to QUIET_AGAIN
  if (prevState == STATE_NOISY && display.getState() == STATE_QUIET_AGAIN) {
    soundSensor.turnOffLED();
  }
  
  // Check button timeout for easter egg
  bool wasEasterEggActive = button.isEasterEggActive();
  button.checkTimeout();
  
  // Re-enable sound sensor and restore display after timeout
  if (button.getPressCount() == 0 && !soundSensor.isEnabled()) {
    soundSensor.setEnabled(true);
  }
  
  if (wasEasterEggActive && !button.isEasterEggActive()) {
    display.updateDisplay();
  }
}
