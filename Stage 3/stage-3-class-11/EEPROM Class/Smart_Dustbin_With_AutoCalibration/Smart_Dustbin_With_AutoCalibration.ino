#include <Servo.h>
#include <LiquidCrystal_I2C.h>  
LiquidCrystal_I2C lcd(0x27,16,2);
Servo myservo;

const int trigPinA = 11;
const int echoPinA = 12;
float durationA;
float distanceA;
float percentA=0;


const int trigPinB = 2;
const int echoPinB = 3;
float durationB;
float distanceB;
float height;

void setup() {
  Serial.begin(9600);
  myservo.attach(6);
  
  pinMode(trigPinA, OUTPUT); // Sets the trigPin as an Output
  pinMode(echoPinA, INPUT); // Sets the echoPin as an Input
  pinMode(trigPinB, OUTPUT); // Sets the trigPin as an Output
  pinMode(echoPinB, INPUT); // Sets the echoPin as an Input
    
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("....Starting....");
  lcd.setCursor(0,1);
  lcd.print("Calibrating.....");
  delay(1000);

  while(distanceA<1)
    {
      digitalWrite(trigPinA, LOW);
      delayMicroseconds(2);
      digitalWrite(trigPinA, HIGH);
      delayMicroseconds(10);
      digitalWrite(trigPinA, LOW);
      durationA = pulseIn(echoPinA, HIGH);
      distanceA= durationA*0.034/2;
    }
    
    height=distanceA;
    
  lcd.setCursor(0,1);
  lcd.print("SUCCESS ");
  lcd.print(height);
    delay(1000);
}

void loop() {
  
    digitalWrite(trigPinB, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPinB, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPinB, LOW);
    durationB = pulseIn(echoPinB, HIGH);
    distanceB= durationB*0.034/2;
    if(distanceB!=0 && distanceB<=5)
    {
      myservo.write(0);
      delay(5000);
    }
    else
    {
      myservo.write(180);
    }
   
    digitalWrite(trigPinA, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPinA, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPinA, LOW);
    durationA = pulseIn(echoPinA, HIGH);
    distanceA= durationA*0.034/2;
    if(distanceA!=0)
    {
      percentA=map(distanceA,height,0.00,0,100);
      Serial.println(percentA);
      
  lcd.setCursor(0,0);
  lcd.print("..My Smart Bin..");
  lcd.setCursor(0,1);
  lcd.print("Fill: ");
  lcd.print(percentA);
  lcd.print("%   ");
    }
}
