// #Roboment_Robotics_Camp
// #Stage_02//#Assignment_10
// Full Name: MD. Al Ami
// ID: 26082018
// Topic: IR_EasPro_Controlier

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
  // put your setup code here, to run once:
  pinMode(9,OUTPUT);
  pinMode(10,OUTPUT);
  pinMode(11,OUTPUT);
  pinMode(12,OUTPUT);
  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {
  // put your main code here, to run repeatedly:
  
   if (IrReceiver.decode()) {
    String ir = String(IrReceiver.decodedIRData.command,HEX);
    Serial.println(ir);

    if(ir=="12") {
      digitalWrite(9,1);
//      lcd.setCursor(0,0);
//      lcd.print("Light =");
//      lcd.print(" On      ");
    }
    else if(ir=="1a") {
      digitalWrite(9,0);
//      lcd.setCursor(0,0);
//      lcd.print("Light =");
//      lcd.print(" Off     ");
    }
    
    else if(ir=="1") digitalWrite(10,1);
    else if(ir=="2") digitalWrite(10,0);
    
    else if(ir=="5") {
      digitalWrite(11,1);
      lcd.setCursor(0,1);
      lcd.print("Lamp=On  ");
    }
    else if(ir=="1b") {
      digitalWrite(11,0);
      lcd.setCursor(0,1);
      lcd.print("Lamp=Off ");
    }
    
    else if(ir=="7") {
      digitalWrite(12,1);
      lcd.setCursor(9,1);
      lcd.print("Fan=On ");
    }
    else if(ir=="9") {
      digitalWrite(12,0);
      lcd.setCursor(9,1);
      lcd.print("Fan=Off");
    }

    IrReceiver.resume();
  }
}