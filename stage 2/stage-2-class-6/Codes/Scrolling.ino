

void setup() {
  pinMode(9,OUTPUT);
  pinMode(10,OUTPUT);
  pinMode(11,OUTPUT);
  pinMode(12,OUTPUT);
}

void loop() {
  digitalWrite(9,1);
  digitalWrite(10,0);
  digitalWrite(11,0);
  digitalWrite(12,0);
  delay(500);
  
  digitalWrite(9,0);
  digitalWrite(10,1);
  digitalWrite(11,0);
  digitalWrite(12,0);
  delay(500);
  
  digitalWrite(9,0);
  digitalWrite(10,0);
  digitalWrite(11,1);
  digitalWrite(12,0);
  delay(500);
  
  digitalWrite(9,0);
  digitalWrite(10,0);
  digitalWrite(11,0);
  digitalWrite(12,1);
  delay(500);
}
