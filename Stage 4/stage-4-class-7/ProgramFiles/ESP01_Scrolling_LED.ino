void setup() {
  // put your setup code here, to run once:
  pinMode(3,OUTPUT);
  pinMode(1,OUTPUT);
  pinMode(0,OUTPUT);
  pinMode(2,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  
  digitalWrite(3,0);
  delay(70);
  digitalWrite(3,1);
  digitalWrite(1,0);
  delay(70);
  digitalWrite(1,1);
  digitalWrite(0,0);
  delay(70);
  digitalWrite(0,1);
  digitalWrite(2,0);
  delay(70);
  digitalWrite(2,1);
  delay(200);
} 
