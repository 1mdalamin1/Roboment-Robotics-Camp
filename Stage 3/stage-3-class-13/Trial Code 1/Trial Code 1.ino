#include <Arduino.h>
#define ina 6
#define M1 7 //pin declar
#define M2 8

#define inb 11
#define M3 9
#define M4 10


int maxSpeed = 200;
int lm=20;
int rm=20; 
int i=0;

long long int tlast = 0;
long int looptime = 0;
float error = 0, lasterror = 0, kp =150, kd = 800, line = 0, PD = 0, PID = 0; // kd=400 and kd=100

int v1=0,v2=0,v3=0,v4=0,v5=0,v6=0,v7=0,v8=0;//sensor values
int s1=0,s2=0,s3=0,s4=0,s5=0,s6=0,s7=0,s8=0;//sensor serial 
int s[8], smin[8]= {0,0,0,0,0,0,0,0}, smax[8] = {1023,1023,1023,1023,1023,1023,1023,1023} ;//for compare

int ref[8]={450,450,450,450,450,450,450,450};  //store 8 value



void sensorRead();
void motor (int left, int right);//function
void normal_line_PD();




void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
pinMode(A0,INPUT);
pinMode(A1,INPUT);
pinMode(A2,INPUT);
pinMode(A3,INPUT);
pinMode(A4,INPUT);
pinMode(A5,INPUT);
pinMode(A6,INPUT);
pinMode(A7,INPUT);

pinMode(M1,OUTPUT);
pinMode(M2,OUTPUT);
pinMode(M3,OUTPUT);
pinMode(M4,OUTPUT);

pinMode(ina,OUTPUT);
pinMode(inb,OUTPUT);


delay(1000);
calibration();
delay(1000);
}
void loop() {
sensorRead();
//Serial.println(s1);
//Serial.println(s2);
//Serial.println(s3);
//Serial.println(s4);
//Serial.println(s5);
//Serial.println(s6);
//Serial.println(s7);
//Serial.println(" ");
normal_line_PD();


  
}





void calibration()

{
  long front = millis();
  while ((millis() - front)<500)
  {
    s[0]=analogRead(A0);
    s[1]=analogRead(A1);
    s[2]=analogRead(A2);
    s[3]=analogRead(A3);
    s[4]=analogRead(A4);
    s[5]=analogRead(A5);
    s[6]=analogRead(A6);
   


    for (i= 0; i <= 7; i++)
    {
      if (s[i]> smin[i]){
        smin[i] = s[i];
      }

        if (s[i]< smax[i]){
        smax[i] = s[i];
        }
      
    }

    motor(100,100);
  }
  Mbreak();
  long back = millis();
  while((millis() -back) < 500)
  {
    s[0]=analogRead(A7);
    s[1]=analogRead(A6);
    s[2]=analogRead(A5);
    s[3]=analogRead(A3);
    s[4]=analogRead(A2);
    s[5]=analogRead(A1);
    s[6]=analogRead(A0);
   


    for (i= 0; i <= 7; i++)
    {
      if (s[i]> smin[i]) {
        smin[i] = s[i];
      }

        if (s[i]< smax[i]){
        smax[i] = s[i];
        }
      
    }
     motor(-100,-100);
  }
  Mbreak();

ref[0] = (smin[0] + smax[0]) / 2;
ref[1] = (smin[1] + smax[1]) / 2;
ref[2] = (smin[2] + smax[2]) / 2;
ref[3] = (smin[3] + smax[3]) / 2;
ref[4] = (smin[4] + smax[4]) / 2;
ref[5] = (smin[5] + smax[5]) / 2;
ref[6] = (smin[6] + smax[6]) / 2;


Serial.println(ref[0]);
Serial.println(ref[1]);
Serial.println(ref[2]);
Serial.println(ref[3]);
Serial.println(ref[4]);
Serial.println(ref[5]);
Serial.println(ref[6]);
Serial.println(ref[7]);

}

void sensorRead()
{
  
    v1= analogRead(A7);
    v2= analogRead(A6);
    v3= analogRead(A5);
    v4= analogRead(A3);
    v5= analogRead(A2);
    v6= analogRead(A1);
    v7= analogRead(A0);
  

if (v1 < ref[0])
  s1=1;
else
  s1=0;
if (v2 < ref[1])
  s2=1;
else
  s2=0;
if (v3 < ref[2])
  s3=1;
else
  s3=0;
if (v4 < ref[3])
  s4=1;
else
  s4=0;
if (v5 < ref[4])
  s5=1;
else
  s5=0;
if (v6 < ref[5])
  s6=1;
else
  s6=0;
if (v7 < ref[6])
  s7=1;
else
  s7=0;


}

void motor(int left,int right)
{
  if (left > maxSpeed)
{left = maxSpeed;
}
  if (left < -maxSpeed)
{left = -maxSpeed;
} 
 if (right > maxSpeed)
{right = maxSpeed;
} 
 if (right < -maxSpeed)
{right = -maxSpeed;
}

int a = 0, b=0, c=0, d=0, e=0, f=0;
if (left < 0)
{
  a = 0;
  b = 1;
  e =left*-1;
}
else
{ 
   a = 1;
  b = 0;
  e =left; 
}
if (right < 0)
{
  c = 0;
  d = 1;
  f =right*-1;
}
else
{ 
   c = 1;
  d = 0;
  f =right;
}
digitalWrite(M1, a);
digitalWrite(M2, b);
analogWrite(ina, e);
digitalWrite(M3, c);
digitalWrite(M4, d);
analogWrite(inb, f);






}

void normal_line_PD()
{

    sensorRead();
  if ((s1 + s2 + s3 + s4 + s5 + s6 + s7) > 0)
  {
      looptime=millis()-tlast;
    line = (s1 * 1 + s2 * 2.5 + s3 * 3.5 + s4 * 4 + s5 * 5 + s6*5.5 + s7 * 6.5 ) / (s1 + s2 + s3 + s4 + s5 + s6 + s7);
    error =4-line;

    PD = (error * kp) + (((error - lasterror) * kd)/looptime);
    PID = PD;

     motor((lm * 10 - PID), (rm * 10 + PID));
    lasterror = error;
    tlast=millis();
}
}
void Mbreak()
{
  motor(0, 0);
  delay(20);
  motor(-10*lm, -10*rm);
  delay(20);
  motor(0, 0);
}
