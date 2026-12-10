void setup() {
  // put your setup code here, to run once:
   pinMode(D5, OUTPUT);
   pinMode(D6, OUTPUT);
   pinMode(D7, OUTPUT);
   pinMode(D8, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(D5,1);
  delay(1000);
  digitalWrite(D5,0);
  digitalWrite(D6,1);
  delay(1000);
  digitalWrite(D6,0);
  digitalWrite(D7,1);
  delay(1000);
  digitalWrite(D7,0);
  digitalWrite(D8,1);
  delay(1000);
  digitalWrite(D8,0);
}
