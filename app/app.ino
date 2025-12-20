// Combined LCD and Sound Sensor code
// LCD displays status, sound sensor toggles LED

#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Sound sensor and LED pins
int sensor = 6; // Connected to digital output of KY-038 sound sensor module
int led = 8; // Connected to positive of led

// RGB LED pins
const int redLED = 11;
const int greenLED = 12;
const int blueLED = 13;

// Button/KeySwitch pin
const int buttonPin = 2;

// RGB LED state tracking
enum RGBState {
  RGB_GREEN,
  RGB_BLUE,
  RGB_RED
};

RGBState currentRGBState = RGB_GREEN;
int lastButtonState = LOW;
int buttonState = LOW;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50; // 50ms debounce delay

// State machine for LCD display
enum DisplayState {
  STATE_DEFAULT,      // "Hello Tobi from" / "Super Cool A-PE"
  STATE_NOISY,        // "Oh no Tobi," / "It's SO NOISY!!!"
  STATE_QUIET_AGAIN   // "Whew! It's" / "Quiet again..."
};

DisplayState currentState = STATE_DEFAULT;
unsigned long stateChangeTime = 0; // Track when state changed
const unsigned long FIVE_SECONDS = 5000; // 5 seconds in milliseconds

// Initialize the liquid crystal library
// 0x27 is the I2C address, 16 is columns, 2 is rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // Initialize sensor and LED pins
  pinMode(sensor, INPUT); // Setting the pin to input for reading data
  pinMode(led, OUTPUT); // Setting the pin to output for turning the led on/off
  
  // Initialize RGB LED pins
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
  
  // Initialize button pin with internal pull-up resistor
  pinMode(buttonPin, INPUT_PULLUP);
  
  // Initialize lcd screen
  lcd.init();
  // Turn on the backlight
  lcd.backlight();
  
  // Display default message on startup
  updateLCD();
  
  // Start with green LED on
  updateRGBLED();
}

void updateLCD() {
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

void checkSoundSensor() {
  int data = digitalRead(sensor); // Reading data from sensor and storing in variable

  // Check for sound detection only when in STATE_DEFAULT state
  if (data == 1 && currentState == STATE_DEFAULT) { // 1 is sent from sensor when loud noise is detected
    // Turn on LED and change to STATE_NOISY state
    digitalWrite(led, HIGH);
    currentState = STATE_NOISY;
    stateChangeTime = millis(); // Record when state changed
    updateLCD(); // Update display immediately
  }
}

void updateStateMachine() {
  unsigned long currentTime = millis();
  
  switch (currentState) {
    case STATE_NOISY:
      // After 5 seconds in STATE_NOISY state, turn off LED and go to STATE_QUIET_AGAIN
      if (currentTime - stateChangeTime >= FIVE_SECONDS) {
        digitalWrite(led, LOW);
        currentState = STATE_QUIET_AGAIN;
        stateChangeTime = currentTime;
        updateLCD(); // Update display immediately
      }
      break;
      
    case STATE_QUIET_AGAIN:
      // After 5 seconds in STATE_QUIET_AGAIN state, go back to STATE_DEFAULT
      if (currentTime - stateChangeTime >= FIVE_SECONDS) {
        currentState = STATE_DEFAULT;
        stateChangeTime = 0;
        updateLCD(); // Update display immediately
      }
      break;
      
    case STATE_DEFAULT:
      // Stay in default state, waiting for sound detection
      break;
  }
}

void updateRGBLED() {
  // Turn off all LEDs first
  digitalWrite(redLED, LOW);
  digitalWrite(greenLED, LOW);
  digitalWrite(blueLED, LOW);
  
  // Turn on the current LED
  switch (currentRGBState) {
    case RGB_GREEN:
      digitalWrite(greenLED, HIGH);
      break;
    case RGB_BLUE:
      digitalWrite(blueLED, HIGH);
      break;
    case RGB_RED:
      digitalWrite(redLED, HIGH);
      break;
  }
}

void checkButtonPress() {
  int reading = digitalRead(buttonPin);
  
  // Check if button state changed (reset debounce timer)
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  // Only update button state if stable for debounce delay
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // If the button state has changed after debounce period
    if (reading != buttonState) {
      buttonState = reading;
      
      // Detect button press (transition from HIGH to LOW for INPUT_PULLUP)
      if (buttonState == LOW) {
        // Cycle to next RGB state
        switch (currentRGBState) {
          case RGB_GREEN:
            currentRGBState = RGB_BLUE;
            break;
          case RGB_BLUE:
            currentRGBState = RGB_RED;
            break;
          case RGB_RED:
            currentRGBState = RGB_GREEN;
            break;
        }
        updateRGBLED();
      }
    }
  }
  
  lastButtonState = reading;
}

void loop() {
  checkSoundSensor();
  updateStateMachine();
  checkButtonPress();
}
