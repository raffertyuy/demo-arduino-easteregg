#ifndef SOUND_SENSOR_H
#define SOUND_SENSOR_H

#include <Arduino.h>

class SoundSensor {
private:
  int sensorPin;
  int ledPin;
  bool enabled;

public:
  SoundSensor(int sensorPin, int ledPin);
  void begin();
  bool checkForSound();
  void turnOnLED();
  void turnOffLED();
  void setEnabled(bool enable);
  bool isEnabled();
};

#endif
