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

// Easter egg tracking
int buttonPressCount = 0;
unsigned long lastPressTime = 0;
const unsigned long EASTER_EGG_TIMEOUT = 3000; // 3 seconds
bool easterEggActive = false;
bool soundSensorEnabled = true; // Track if sound sensor is enabled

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

void displayEasterEgg(int count) {
  lcd.clear();
  
  if (count == 7) {
    lcd.setCursor(0, 0);
    lcd.print("Hey Toby,");
    lcd.setCursor(0, 1);
    lcd.print("What's up?");
  }
  else if (count == 10) {
    lcd.setCursor(0, 0);
    lcd.print("Hello Tobi,");
    lcd.setCursor(0, 1);
    lcd.print("Can I help you?");
  }
  else if (count == 15) {
    lcd.setCursor(0, 0);
    lcd.print("Why do you keep");
    lcd.setCursor(0, 1);
    lcd.print("pressing me?");
  }
  else if (count == 20) {
    lcd.setCursor(0, 0);
    lcd.print("STOP PRESSING!");
    lcd.setCursor(0, 1);
    lcd.print("I'm gonna cry!");
  }
  else if (count == 25) {
    lcd.setCursor(0, 0);
    lcd.print("Could you please");
    lcd.setCursor(0, 1);
    lcd.print("STOP?!?!");
  }
  else if (count == 30) {
    lcd.setCursor(0, 0);
    lcd.print("TOBI!!!");
    lcd.setCursor(0, 1);
    lcd.print("STOP PRESSING!");
  }
  else if (count == 35) {
    lcd.setCursor(0, 0);
    lcd.print("If you press me");
    lcd.setCursor(0, 1);
    lcd.print("one more time...");
  }
  else if (count == 40) {
    lcd.setCursor(0, 0);
    lcd.print("That's it! I'm");
    lcd.setCursor(0, 1);
    lcd.print("telling your mom");
  }
  else if (count == 45) {
    lcd.setCursor(0, 0);
    lcd.print("WAAAAAAAAAAAA!!!");
    lcd.setCursor(0, 1);
    lcd.print("    MOMMY!!!    ");
  }
  else if (count >= 50) {
    lcd.setCursor(0, 0);
    lcd.print("I give up...");
    lcd.setCursor(0, 1);
    lcd.print(count);
    lcd.print("x pressed.");
  }
}

void checkSoundSensor() {
  // Only check sound sensor if it's enabled
  if (!soundSensorEnabled) {
    return;
  }
  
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
        unsigned long currentTime = millis();
        
        // Check if last press was within 3 seconds
        if (currentTime - lastPressTime <= EASTER_EGG_TIMEOUT) {
          buttonPressCount++;
        } else {
          // Reset counter if timeout exceeded
          buttonPressCount = 1;
          easterEggActive = false;
        }
        
        // Disable sound sensor when consecutive presses detected
        if (buttonPressCount >= 2 && soundSensorEnabled) {
          soundSensorEnabled = false;
          // Turn off sensor LED and reset to default state
          digitalWrite(led, LOW);
          if (currentState != STATE_DEFAULT) {
            currentState = STATE_DEFAULT;
            updateLCD();
          }
        }
        
        lastPressTime = currentTime;
        
        // Check for easter egg triggers
        if (buttonPressCount == 7 || buttonPressCount == 10 || 
            buttonPressCount == 15 || buttonPressCount == 20 || 
            buttonPressCount == 25 || buttonPressCount == 30 || 
            buttonPressCount == 35 || buttonPressCount == 40 || 
            buttonPressCount == 45 || buttonPressCount>= 50) {
          easterEggActive = true;
          displayEasterEgg(buttonPressCount);
        }
        
        // Always cycle RGB LED on button press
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

void checkEasterEggTimeout() {
  // Reset counter if no press for more than 3 seconds
  if (buttonPressCount > 0 && (millis() - lastPressTime) > EASTER_EGG_TIMEOUT) {
    buttonPressCount = 0;
    
    // Re-enable sound sensor
    if (!soundSensorEnabled) {
      soundSensorEnabled = true;
    }
    
    if (easterEggActive) {
      easterEggActive = false;
      // Restore normal display
      updateLCD();
    }
  }
}

void loop() {
  checkSoundSensor();
  updateStateMachine();
  checkButtonPress();
  checkEasterEggTimeout();
}
