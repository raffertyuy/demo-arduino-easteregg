#include "SoundSensor.h"
#include <Arduino.h>

SoundSensor::SoundSensor(int sensorPin, int ledPin) 
  : sensorPin(sensorPin), ledPin(ledPin), enabled(true) {}

void SoundSensor::begin() {
  pinMode(sensorPin, INPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
}

bool SoundSensor::checkForSound() {
  if (!enabled) {
    return false;
  }
  
  int data = digitalRead(sensorPin);
  return (data == 1); // 1 is sent from sensor when loud noise is detected
}

void SoundSensor::turnOnLED() {
  digitalWrite(ledPin, HIGH);
}

void SoundSensor::turnOffLED() {
  digitalWrite(ledPin, LOW);
}

void SoundSensor::setEnabled(bool enable) {
  enabled = enable;
  if (!enabled) {
    turnOffLED();
  }
}

bool SoundSensor::isEnabled() {
  return enabled;
}
