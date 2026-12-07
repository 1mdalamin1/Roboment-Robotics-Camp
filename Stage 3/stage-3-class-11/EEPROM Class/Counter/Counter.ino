#include <LiquidCrystal_I2C.h>  
LiquidCrystal_I2C lcd(0x27,16,2);
int i;

void setup() {
        
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("....Roboment....");
  lcd.setCursor(0,1);
  lcd.print("Robotics Camp...");
  delay(1000);
  lcd.setCursor(0,1);
  lcd.print("                ");

}

void loop() {
  i++;
  
  lcd.setCursor(0,0);
  lcd.print("....Counter....");
  lcd.setCursor(6,1);
  lcd.print(i);
  delay(1000);

}
