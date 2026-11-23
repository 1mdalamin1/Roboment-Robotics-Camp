


void setup() {
  Serial.begin(9600);
  
}

void loop() {
  Serial.print("Light Sensor Value=");
  Serial.println(analogRead(A3));
  Serial.print("Pin 12 Value=");
  Serial.println(digitalRead(12));
  Serial.print("Pin 11 Value=");
  Serial.println(digitalRead(11));
  Serial.print("Pin 10 Value=");
  Serial.println(digitalRead(10));
  Serial.print("Pin 9 Value=");
  Serial.println(digitalRead(9));
  Serial.println();
  delay(500);

}
