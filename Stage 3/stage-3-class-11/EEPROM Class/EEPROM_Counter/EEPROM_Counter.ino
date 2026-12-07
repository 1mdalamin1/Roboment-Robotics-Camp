#include <EEPROM.h>

#include <LiquidCrystal_I2C.h>  
LiquidCrystal_I2C lcd(0x27,16,2);
int i;

void setup() { 
  i=EEPROM.read(0);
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
  lcd.setCursor(0,1);
  lcd.print("LV= ");
  lcd.print(i);
  
  
}

void loop() {
  i++;
  lcd.setCursor(0,0);
  lcd.print("....Counter....");
  lcd.setCursor(9,1);
  lcd.print("RV=");
  lcd.print(i);
  EEPROM.write(0, i);
  delay(1000);
}
