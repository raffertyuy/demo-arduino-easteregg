#ifndef EASTER_EGG_H
#define EASTER_EGG_H

#include <LiquidCrystal_I2C.h>

class EasterEgg {
public:
  static void display(LiquidCrystal_I2C& lcd, int count);
};

#endif
