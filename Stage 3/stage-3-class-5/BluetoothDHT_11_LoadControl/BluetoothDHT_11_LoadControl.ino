
#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11_PIN A3

void setup(){
  pinMode(12,OUTPUT);
  pinMode(11,OUTPUT);
  pinMode(10,OUTPUT);
  pinMode(9,OUTPUT);
  Serial.begin(9600);
}

void loop(){
    if(Serial.available()>0)
   {     
      char data= Serial.read(); 
      switch(data)
      {
        case 'A': digitalWrite(12, HIGH);break; 
        case 'a': digitalWrite(12, LOW);break;
        case 'B': digitalWrite(11, HIGH);break; 
        case 'b': digitalWrite(11, LOW);break;
        case 'C': digitalWrite(10, HIGH);break; 
        case 'c': digitalWrite(10, LOW);break;
        case 'D': digitalWrite(9, HIGH);break; 
        case 'd': digitalWrite(9, LOW);break;
        default : break;
      }
   }
   delay(50);
  
  DHT.read(DHT11_PIN);
  Serial.print("Temp:");
  Serial.print(DHT.temperature);
  Serial.print("  Hum:");
  Serial.println(DHT.humidity);
}
