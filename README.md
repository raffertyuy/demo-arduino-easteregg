# Arduino Uno Application

Interactive Arduino application with sound detection, RGB LED control, and hidden easter eggs.

## Hardware

- Arduino Uno
- LCD Display (I2C, 16x2)
- Sound Sensor (KY-038)
- RGB LED
- Status LED
- Button/KeySwitch

## Pin Configuration

| Component | Pin |
|-----------|-----|
| Sound Sensor | Digital 6 |
| Status LED | Digital 8 |
| Red LED | Digital 11 |
| Green LED | Digital 12 |
| Blue LED | Digital 13 |
| Button | Digital 2 |
| LCD Display | I2C (A4/A5) |

## Features

### Sound Sensor
Detects loud noises and displays different messages on LCD through a state machine cycle. Status LED turns on when noise is detected.

### RGB LED Control
Button press cycles through green → blue → red colors.

### Easter Eggs
Press the button rapidly (within 3-second intervals) to trigger hidden messages at specific counts: 7, 10, 15, 20, 25, 30, 35, 40, 45, and 50+ presses. Sound sensor temporarily disables during easter egg sequences.

## Dependencies

- `LiquidCrystal_I2C.h` (included in `libraries/` folder)

## Project Structure

- **app/** - Main Arduino source code
- **libraries/** - Arduino library files that the main code depends on
- **tutorials/** - Example Arduino sketches for learning (Blink, LCD, SoundSensor). These are not used by the main code.

The main Arduino sketch file is located at `app/app.ino`.

## Usage

Upload `app/app.ino` to your Arduino Uno and wire components according to the pin configuration above.
