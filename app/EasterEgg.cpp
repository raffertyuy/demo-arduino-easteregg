#include "EasterEgg.h"

struct Message {
  const char* line1;
  const char* line2;
};

const Message messages[] = {
  {"Hey Toby,", "What's up?"},              // 5-9
  {"Hello Tobi,", "Can I help you?"},       // 10-14
  {"Why do you keep", "pressing me?"},      // 15-19
  {"STOP PRESSING!", "I'm gonna cry!"},     // 20-24
  {"Could you please", "STOP?!?!"},         // 25-29
  {"TOBI!!!", "STOP PRESSING!"},            // 30-34
  {"If you press me", "one more time..."},  // 35-39
  {"That's it! I'm", "telling your mom"},   // 40-44
  {"WAAAAAAAAAAAA!!!", "    MOMMY!!!    "}  // 45-49
};

const int MESSAGE_COUNT = sizeof(messages) / sizeof(messages[0]);

void EasterEgg::display(LiquidCrystal_I2C& lcd, int count) {
  lcd.clear();
  
  if (count >= 50) {
    lcd.setCursor(0, 0);
    lcd.print("I give up...");
    lcd.setCursor(0, 1);
    lcd.print(count);
    lcd.print("x pressed.");
  }
  else if (count >= 5) {
    int messageIndex = (count - 5) / 5;
    if (messageIndex >= MESSAGE_COUNT) {
      messageIndex = MESSAGE_COUNT - 1;
    }
    
    lcd.setCursor(0, 0);
    lcd.print(messages[messageIndex].line1);
    lcd.setCursor(0, 1);
    lcd.print(messages[messageIndex].line2);
  }
}
