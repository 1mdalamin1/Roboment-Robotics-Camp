/*
Install all the required libraries and 
then run this program.

-Abdullah Al-Kibria
-CSE 3/2
-DUET
*/


#include <IRremote.hpp>

const int IR_RECEIVE_PIN = 5;

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {
  if (IrReceiver.decode()) {
    String ir = String(IrReceiver.decodedIRData.command,HEX);
    Serial.println(ir);
    
    IrReceiver.resume();
  }

}
