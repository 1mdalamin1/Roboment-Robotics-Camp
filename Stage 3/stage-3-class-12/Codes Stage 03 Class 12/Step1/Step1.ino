int sensorValue;
int MinValue=0;
int MaxValue=1023;
int RefValue;
int i=0;
void setup() {
  Serial.begin(9600);
  sensorValue=analogRead(A0);
  MinValue=analogRead(A0);
  MaxValue=analogRead(A0);
}

void loop() {
    while (i <= 50)
    {
      sensorValue=analogRead(A0);
      if (sensorValue< MinValue) MinValue = sensorValue;
      if (sensorValue> MaxValue) MaxValue = sensorValue;
      Serial.print("sensorValue");
      Serial.print(i);
      Serial.print("=");
      Serial.print(sensorValue);

      Serial.print(", MinValue");
      Serial.print(i);
      Serial.print("=");
      Serial.print(MinValue);

      Serial.print(", MaxValue");
      Serial.print(i);
      Serial.print("=");
      Serial.println(MaxValue);
      delay(50);
          if(i==50)
        {
          RefValue=(MinValue+MaxValue/2);
          Serial.println(RefValue); 
        }
      i++;
    }
}
