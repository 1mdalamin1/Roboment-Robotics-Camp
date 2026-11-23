#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);

void setup() {
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Hate Toiri হাতে তৈরি");
  lcd.setCursor(0,1);
  lcd.print("hatetoiri.top");
  delay(3000);

}

void loop() {
  lcd.setCursor(0,0);
  lcd.print("Light Value=");
  lcd.print(analogRead(A3));
  lcd.print("    ");
 
  lcd.setCursor(0,1);
  lcd.print("Wifi Value=");
  lcd.print(digitalRead(12));
  lcd.print(digitalRead(11));
  lcd.print(digitalRead(10));
  lcd.print(digitalRead(9));
 
}
