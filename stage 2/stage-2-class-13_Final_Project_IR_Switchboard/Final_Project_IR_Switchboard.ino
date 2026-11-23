#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);

#include <IRremote.hpp>

const int IR_RECEIVE_PIN = 5;

void setup() {
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("...Hate Toiri...");
  lcd.setCursor(0,1);
  lcd.print(" hatetoiri.top");
  delay(3000);
  
  pinMode(A2,OUTPUT);
  pinMode(A3,OUTPUT);
  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {
  // put your main code here, to run repeatedly:
  
   if (IrReceiver.decode()) {
    String ir = String(IrReceiver.decodedIRData.command,HEX);
    Serial.println(ir);

    if(ir=="5") {
      digitalWrite(A2,1);
      lcd.setCursor(0,1);
      lcd.print("Lamp=On  ");
    }
    else if(ir=="1b") {
      digitalWrite(A2,0);
      lcd.setCursor(0,1);
      lcd.print("Lamp=Off ");
    }
    
    else if(ir=="7") {
      digitalWrite(A3,1);
      lcd.setCursor(9,1);
      lcd.print("Fan=On ");
    }
    else if(ir=="9") {
      digitalWrite(A3,0);
      lcd.setCursor(9,1);
      lcd.print("Fan=Off");
    }

    IrReceiver.resume();
  }
}