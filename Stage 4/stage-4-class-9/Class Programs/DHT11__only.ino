#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11_PIN 2

void setup(){
  Serial.begin(9600);
}

void loop(){
  DHT.read(DHT11_PIN);
  Serial.print("Temp:");
  Serial.print(DHT.temperature);
  Serial.print("  Hum:");
  Serial.println(DHT.humidity);
}
