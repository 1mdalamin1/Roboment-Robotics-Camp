int s[7];
int smin[7]= {0,0,0,0,0,0,0};
int smax[7] = {1023,1023,1023,1023,1023,1023,1023};
int ref[7]={450,450,450,450,450,450,450};

int s1,s2,s3,s4,s5,s6,s7;

int i=0;
void setup() {
Serial.begin(9600);
Serial.println("ok");
    delay(500);
Serial.println("Start");

      
  long front = millis();
  while ((millis() - front)<1000)
  {
    s[0]=analogRead(A0);
    s[1]=analogRead(A1);
    s[2]=analogRead(A2);
    s[3]=analogRead(A3);
    s[4]=analogRead(A5);
    s[5]=analogRead(A6);
    s[6]=analogRead(A7);

    for (i= 0; i <= 7; i++)
    {
      if (s[i]> smin[i]) smin[i] = s[i];
      if (s[i]< smax[i]) smax[i] = s[i];
    }
    if ((millis() - front)==1000)
    {
        ref[0] = (smin[0] + smax[0]) / 2;
        ref[1] = (smin[1] + smax[1]) / 2;
        ref[2] = (smin[2] + smax[2]) / 2;
        ref[3] = (smin[3] + smax[3]) / 2;
        ref[4] = (smin[4] + smax[4]) / 2;
        ref[5] = (smin[5] + smax[5]) / 2;
        ref[6] = (smin[6] + smax[6]) / 2;

        Serial.print(ref[0]);Serial.print(",");
        Serial.print(ref[1]);Serial.print(",");
        Serial.print(ref[2]);Serial.print(",");
        Serial.print(ref[3]);Serial.print(",");
        Serial.print(ref[4]);Serial.print(",");
        Serial.print(ref[5]);Serial.print(",");
        Serial.println(ref[6]);
    }
  }
  
Serial.println("Done");

}

void loop() {
      if (analogRead(A0) < ref[0])  s1=0; else  s1=1;
      if (analogRead(A1) < ref[1])  s2=0; else  s2=1;
      if (analogRead(A2) < ref[2])  s3=0; else  s3=1;
      if (analogRead(A3) < ref[3])  s4=0; else  s4=1;
      if (analogRead(A5) < ref[4])  s5=0; else  s5=1;
      if (analogRead(A6) < ref[5])  s6=0; else  s6=1;
      if (analogRead(A7) < ref[6])  s7=0; else  s7=1;
      Serial.print(s1);
      Serial.print(s2);
      Serial.print(s3);
      Serial.print(s4);
      Serial.print(s5);
      Serial.print(s6);
      Serial.println(s7);
  }
