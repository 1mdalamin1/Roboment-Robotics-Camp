void setup() {
    pinMode(3,OUTPUT);
    pinMode(1,OUTPUT);
    pinMode(0,OUTPUT);
    pinMode(2,OUTPUT);

    digitalWrite(3,1);digitalWrite(1,1);digitalWrite(0,1);digitalWrite(2,1);
}

void loop() {
    digitalWrite(3,0);delay(50);digitalWrite(1,0);delay(50);digitalWrite(0,0);delay(50);digitalWrite(2,0);delay(50);
    digitalWrite(3,1);delay(50);digitalWrite(1,1);delay(50);digitalWrite(0,1);delay(50);digitalWrite(2,1);delay(50);
}
