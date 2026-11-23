#include <Servo.h>

Servo myservo;

float duration;
float distance;


void setup() {
  pinMode(11,OUTPUT);
  pinMode(12,INPUT);
  Serial.begin(9600);
  myservo.attach(6);

}

void loop() {
  digitalWrite(11,LOW);
  delayMicroseconds(2);
  digitalWrite(11,HIGH);
  delayMicroseconds(10);
  digitalWrite(11,LOW);

  duration=pulseIn(12,HIGH);
  distance=340*duration/20000;
  if(distance>2)
  {
    Serial.println(distance);

//    int Degree=map(x,inputLow,inputHigh,outputLow,outputHigh);
      int Degree=map(distance,2,40,0,180);
      myservo.write(Degree);
  }

    

}
