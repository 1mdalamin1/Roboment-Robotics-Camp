int i;
void setup() {
  pinMode(5,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(7,OUTPUT);
  
  pinMode(8,OUTPUT);
  pinMode(9,OUTPUT);
  pinMode(10,OUTPUT);

}

void loop() {
//Left
  digitalWrite(6,1);
  digitalWrite(7,0);
  analogWrite(5,220);
  
//Right
  digitalWrite(8,0);
  digitalWrite(9,1);
  analogWrite(10,255);

}
