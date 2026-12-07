int sensorValue1,sensorValue2,sensorValue3,sensorValue4,sensorValue5,sensorValue6,sensorValue7;
int MinValue1=0,MinValue2=0,MinValue3=0,MinValue4=0,MinValue5=0,MinValue6=0,MinValue7=0;
int MaxValue1=1023,MaxValue2=1023,MaxValue3=1023,MaxValue4=1023,MaxValue5=1023,MaxValue6=1023,MaxValue7=1023;
int RefValue1,RefValue2,RefValue3,RefValue4,RefValue5,RefValue6,RefValue7;
int i=0;
void setup() {
Serial.begin(9600);
  sensorValue1=analogRead(A0);
  MinValue1=analogRead(A0);
  MaxValue1=analogRead(A0);

  sensorValue2=analogRead(A1);
  MinValue2=analogRead(A1);
  MaxValue2=analogRead(A1);

  sensorValue3=analogRead(A2);
  MinValue3=analogRead(A2);
  MaxValue3=analogRead(A2);

  sensorValue4=analogRead(A3);
  MinValue4=analogRead(A3);
  MaxValue4=analogRead(A3);

  sensorValue5=analogRead(A5);
  MinValue5=analogRead(A5);
  MaxValue5=analogRead(A5);

  sensorValue6=analogRead(A6);
  MinValue6=analogRead(A6);
  MaxValue6=analogRead(A6);

  sensorValue7=analogRead(A7);
  MinValue7=analogRead(A7);
  MaxValue7=analogRead(A7);
}

void loop() {

    while (i <= 50)
    {
      sensorValue1=analogRead(A0);
      if (sensorValue1< MinValue1) MinValue1 = sensorValue1;
      if (sensorValue1> MaxValue1) MaxValue1 = sensorValue1;

      sensorValue2=analogRead(A1);
      if (sensorValue2< MinValue2) MinValue2 = sensorValue2;
      if (sensorValue2> MaxValue2) MaxValue2 = sensorValue2;

      sensorValue3=analogRead(A2);
      if (sensorValue3< MinValue3) MinValue3 = sensorValue3;
      if (sensorValue3> MaxValue3) MaxValue3 = sensorValue3;

      sensorValue4=analogRead(A3);
      if (sensorValue4< MinValue4) MinValue4 = sensorValue4;
      if (sensorValue4> MaxValue4) MaxValue4 = sensorValue4;

      sensorValue5=analogRead(A5);
      if (sensorValue5< MinValue5) MinValue5 = sensorValue5;
      if (sensorValue5> MaxValue5) MaxValue5 = sensorValue5;

      sensorValue6=analogRead(A6);
      if (sensorValue6< MinValue6) MinValue6 = sensorValue6;
      if (sensorValue6> MaxValue6) MaxValue6 = sensorValue6;

      sensorValue7=analogRead(A7);
      if (sensorValue7< MinValue7) MinValue7 = sensorValue7;
      if (sensorValue7> MaxValue7) MaxValue7 = sensorValue7;

      
      Serial.println(i); 
      Serial.print("s1"); Serial.print("="); Serial.print(sensorValue1);
      Serial.print(", Mn1");Serial.print("="); Serial.print(MinValue1);
      Serial.print(", Mx1");Serial.print("=");Serial.println(MaxValue1);
      
      Serial.print("s2"); Serial.print("="); Serial.print(sensorValue2);
      Serial.print(", Mn2");Serial.print("="); Serial.print(MinValue2);
      Serial.print(", Mx2");Serial.print("=");Serial.println(MaxValue2);
      
      Serial.print("s3"); Serial.print("="); Serial.print(sensorValue3);
      Serial.print(", Mn3");Serial.print("="); Serial.print(MinValue3);
      Serial.print(", Mx3");Serial.print("=");Serial.println(MaxValue3);
      
      Serial.print("s4"); Serial.print("="); Serial.print(sensorValue4);
      Serial.print(", Mn4");Serial.print("="); Serial.print(MinValue4);
      Serial.print(", Mx4");Serial.print("=");Serial.println(MaxValue4);
      
      Serial.print("s5"); Serial.print("="); Serial.print(sensorValue5);
      Serial.print(", Mn5");Serial.print("="); Serial.print(MinValue5);
      Serial.print(", Mx5");Serial.print("=");Serial.println(MaxValue5);
      
      Serial.print("s6"); Serial.print("="); Serial.print(sensorValue6);
      Serial.print(", Mn6");Serial.print("="); Serial.print(MinValue6);
      Serial.print(", Mx6");Serial.print("=");Serial.println(MaxValue6);
      
      Serial.print("s7"); Serial.print("="); Serial.print(sensorValue7);
      Serial.print(", Mn7");Serial.print("="); Serial.print(MinValue7);
      Serial.print(", Mx7");Serial.print("=");Serial.println(MaxValue7);
       if(i==50)
        {
          RefValue1=((MinValue1+MaxValue1)/2);
          RefValue2=((MinValue2+MaxValue2)/2);
          RefValue3=((MinValue3+MaxValue3)/2);
          RefValue4=((MinValue4+MaxValue4)/2);
          RefValue5=((MinValue5+MaxValue5)/2);
          RefValue6=((MinValue6+MaxValue6)/2);
          RefValue7=((MinValue7+MaxValue7)/2);
          
          Serial.print("Ref1="); 
          Serial.print(RefValue1); 
          Serial.print(", Ref2="); 
          Serial.print(RefValue2); 
          Serial.print(", Ref3="); 
          Serial.print(RefValue3); 
          Serial.print(", Ref4="); 
          Serial.print(RefValue4); 
          Serial.print(", Ref5="); 
          Serial.print(RefValue5); 
          Serial.print(", Ref6="); 
          Serial.print(RefValue6); 
          Serial.print(", Ref7="); 
          Serial.println(RefValue7);
        }
      i++;
    }
}
