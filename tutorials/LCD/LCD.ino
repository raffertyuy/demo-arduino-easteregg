// |———————————————————————————————————————————————————————| 
// |  made by Arduino_uno_guy 11/13/2019                   |
// |   https://create.arduino.cc/projecthub/arduino_uno_guy|
//  |———————————————————————————————————————————————————————|

#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Initialize the liquid crystal library
// 0x27 is the I2C address, 16 is columns, 2 is rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // Initialize lcd screen
  lcd.init();
  // Turn on the backlight
  lcd.backlight();
}

void loop() {
  // Wait for a second
  delay(1000); // Added missing semicolon

  // Tell the screen to write on the top row
  lcd.setCursor(0, 0);
  // Tell the screen to write on the top row
  lcd.print("Hello Tobi from"); // Fixed "curly" quotes to straight quotes

  // Tell the screen to write on the bottom row
  lcd.setCursor(0, 1);
  // Tell the screen to write on the bottom row
  lcd.print("Super Cool A-PE"); // Fixed "curly" quotes to straight quotes
}