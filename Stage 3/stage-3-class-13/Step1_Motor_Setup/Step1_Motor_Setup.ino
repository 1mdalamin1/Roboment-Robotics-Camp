#define EnA 6
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 10
#define EnB 11
int ValueIn1 = 1, ValueIn2=0, ValueIn3=1, ValueIn4=0, ValueEnA=180, ValueEnB=255;

void setup() {
pinMode(IN1,OUTPUT);
pinMode(IN2,OUTPUT);
pinMode(IN3,OUTPUT);
pinMode(IN4,OUTPUT);

pinMode(EnA,OUTPUT);
pinMode(EnB,OUTPUT);
}

void loop() {
  digitalWrite(IN1, ValueIn1);
  digitalWrite(IN2, ValueIn2);
  analogWrite(EnA, ValueEnA);
  digitalWrite(IN3, ValueIn3);
  digitalWrite(IN4, ValueIn4);
  analogWrite(EnB, ValueEnB);
}
