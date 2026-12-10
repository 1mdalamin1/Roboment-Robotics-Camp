#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);


void setup() {
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("....Starting....");
  lcd.setCursor(0,1);
  lcd.print("Please Wait...");

}

void loop() {

  lcd.setCursor(0,0);
  lcd.print("...Welcome to...");
  lcd.setCursor(0,1);
  lcd.print(".Robotics Camp..");
}
