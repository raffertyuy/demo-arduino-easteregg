#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// PIN CONFIGURATION
// ============================================================================

// Sound Sensor Module
#define SENSOR_PIN 6              // Sound sensor digital output pin
#define SENSOR_LED_PIN 8          // LED indicator for sound detection

// RGB LED Module
#define RED_LED_PIN 11            // Red LED pin
#define GREEN_LED_PIN 12          // Green LED pin
#define BLUE_LED_PIN 13           // Blue LED pin

// Button Control Module
#define BUTTON_PIN 2              // Button input pin (INPUT_PULLUP)

// LCD Display Module
#define LCD_I2C_ADDRESS 0x27      // I2C address for LCD display
#define LCD_COLS 16               // Number of columns on LCD
#define LCD_ROWS 2                // Number of rows on LCD

// ============================================================================
// TIMING CONFIGURATION
// ============================================================================

// Button Control Timing
#define DEBOUNCE_DELAY 50         // Button debounce delay in milliseconds
#define EASTER_EGG_TIMEOUT 3000   // Timeout for easter egg trigger in milliseconds

// LCD Display Timing
#define LCD_STATE_DURATION 5000   // Duration for each LCD state in milliseconds

// Easter Egg Trigger
#define EASTER_EGG_THRESHOLD 5    // Number of button presses to trigger easter egg

#endif
