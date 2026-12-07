int s[7];
int smin[7]= {0,0,0,0,0,0,0};
int smax[7] = {1023,1023,1023,1023,1023,1023,1023};
int ref[7]={450,450,450,450,450,450,450};

int i=0;
void setup() {
    delay(500);
Serial.begin(9600);
    s[0]=analogRead(A0);
    s[1]=analogRead(A1);
    s[2]=analogRead(A2);
    s[3]=analogRead(A3);
    s[4]=analogRead(A5);
    s[5]=analogRead(A6);
    s[6]=analogRead(A7);
      Serial.println("Start");

}

void loop() {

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
      if (s[i]< smin[i]) smin[i] = s[i];
      if (s[i]> smax[i]) smax[i] = s[i];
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

 
  
}
