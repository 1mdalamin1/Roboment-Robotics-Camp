#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);

#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11_PIN 5



void setup() {
  
  
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("....Roboment....");
  lcd.setCursor(0,1);
  lcd.print("Robotics Camp");
  delay(3000);

}

void loop() {
  DHT.read(DHT11_PIN);

  if(DHT.temperature!=255)
  {
    lcd.setCursor(0,0);
    lcd.print("Temp= ");
    lcd.print(DHT.temperature);
    lcd.print("C       ");
  }
  
  if(DHT.humidity!=255)
  {
    lcd.setCursor(0,1);
    lcd.print("Hum= ");
    lcd.print(DHT.humidity);
    lcd.print("%       ");
  } 
}
