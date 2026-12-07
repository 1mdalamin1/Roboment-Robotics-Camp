int i=0;
int s[7];
int smin[7]= {0,0,0,0,0,0,0};
int smax[7] = {1023,1023,1023,1023,1023,1023,1023};
int ref[7]={450,450,450,450,450,450,450};
int s1,s2,s3,s4,s5,s6,s7;


int maxSpeedLeft = 200;
int maxSpeedRight = 160;
long long int tlast = 0;
long int looptime = 0;
float error = 0, lasterror = 0, kp =150, kd = 800, line = 0, PD = 0; // kd=400 and kd=100

#define EnA 6
#define IN1 7
#define IN2 8

#define EnB 11
#define IN3 9
#define IN4 10
int ValueIn1 = 0, ValueIn2=0, ValueIn3=0, ValueIn4=0, ValueEnA=0, ValueEnB=0;
void motor (int left, int right);
void sensorRead();
void normal_line_PD();

void setup() {
pinMode(IN1,OUTPUT);
pinMode(IN2,OUTPUT);
pinMode(IN3,OUTPUT);
pinMode(IN4,OUTPUT);

pinMode(EnA,OUTPUT);
pinMode(EnB,OUTPUT);
    delay(1500);
Serial.begin(9600);
Serial.println("Start");

      
  long front = millis();
  while ((millis() - front)<1000)
  {
    s[0]=analogRead(A7);
    s[1]=analogRead(A6);
    s[2]=analogRead(A5);
    s[3]=analogRead(A3);
    s[4]=analogRead(A2);
    s[5]=analogRead(A1);
    s[6]=analogRead(A0);

    for (i= 0; i < 7; i++)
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
    }
    motor(100,100);
  }
  motor(0,0);

}

void loop() {
  sensorRead();
  normal_line_PD();
}

void sensorRead()
  {
  if (analogRead(A7) < ref[0])  s1=1; else  s1=0;
  if (analogRead(A6) < ref[1])  s2=1; else  s2=0;
  if (analogRead(A5) < ref[2])  s3=1; else  s3=0;
  if (analogRead(A3) < ref[3])  s4=1; else  s4=0;
  if (analogRead(A2) < ref[4])  s5=1; else  s5=0;
  if (analogRead(A1) < ref[5])  s6=1; else  s6=0;
  if (analogRead(A0) < ref[6])  s7=1; else  s7=0;
  }


void normal_line_PD()
{
    sensorRead();
    if ((s1 + s2 + s3 + s4 + s5 + s6 + s7) > 0)
    {
      looptime=millis()-tlast;
      line = (s1*1 + s2*2.5 + s3*3.5 + s4*4 + s5*5 + s6*5.5 + s7*6.5 ) / (s1 + s2 + s3 + s4 + s5 + s6 + s7);
      error =4-line;
  
      PD = (error * kp) + (((error - lasterror) * kd)/looptime);
      motor((maxSpeedLeft - PD), (maxSpeedRight + PD));
      
      lasterror = error;
      tlast=millis();
  }
}


void motor(int left,int right)
{
  if (left < 0)
  {
    ValueIn1 = 0;
    ValueIn2 = 1;
    ValueEnA =left*-1;
  }
  else
  { 
    ValueIn1 = 1;
    ValueIn2 = 0;
    ValueEnA =left; 
  }
  if (right < 0)
  {
    ValueIn3 = 0;
    ValueIn4 = 1;
    ValueEnB =right*-1.4;
  }
  else
  { 
    ValueIn3 = 1;
    ValueIn4 = 0;
    ValueEnB =right*1.4;
  }

  if (ValueEnA > maxSpeedLeft) ValueEnA = maxSpeedLeft;
  if (ValueEnB > maxSpeedRight) ValueEnB = maxSpeedRight;
  digitalWrite(IN1, ValueIn1);
  digitalWrite(IN2, ValueIn2);
  analogWrite(EnA, ValueEnA);
  digitalWrite(IN3, ValueIn3);
  digitalWrite(IN4, ValueIn4);
  analogWrite(EnB, ValueEnB);
}
