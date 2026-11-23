void setup() {
  pinMode(9,OUTPUT);
  Serial.begin(9600);
}

void loop() {
  Serial.print("Light Sensor Value=");
  Serial.println(analogRead(A3));

  if(analogRead(A3)<=800)
  {
    
      digitalWrite(9,1);

  }

  else
  {
    delay(3000);
    if(analogRead(A3)>=800)
    {
    digitalWrite(9,0);
    }
  }

  
  delay(500);
}
