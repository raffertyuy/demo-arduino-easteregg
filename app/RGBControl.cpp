#include "RGBControl.h"
#include <Arduino.h>

RGBControl::RGBControl(int redPin, int greenPin, int bluePin) 
  : redPin(redPin), greenPin(greenPin), bluePin(bluePin), currentState(RGB_GREEN) {}

void RGBControl::begin() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  update();
}

void RGBControl::cycleColor() {
  switch (currentState) {
    case RGB_GREEN:
      currentState = RGB_BLUE;
      break;
    case RGB_BLUE:
      currentState = RGB_RED;
      break;
    case RGB_RED:
      currentState = RGB_GREEN;
      break;
  }
  update();
}

RGBState RGBControl::getCurrentState() {
  return currentState;
}

void RGBControl::update() {
  // Turn off all LEDs first
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);
  
  // Turn on the current LED
  switch (currentState) {
    case RGB_GREEN:
      digitalWrite(greenPin, HIGH);
      break;
    case RGB_BLUE:
      digitalWrite(bluePin, HIGH);
      break;
    case RGB_RED:
      digitalWrite(redPin, HIGH);
      break;
  }
}
