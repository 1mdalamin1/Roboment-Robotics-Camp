#include "FirebaseESP8266.h"
#include <ESP8266WiFi.h>

#define FIREBASE_HOST "iotmonitoring-668a0-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "zKGFa9oFvrrVrSyrswXekVlcBxo1xzUepwRwR4jq"
#define WIFI_SSID "Project"
#define WIFI_PASSWORD "12345678"

FirebaseData firebaseData,loadData;
FirebaseJson json;

int Connector=D4;

#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);


const int trigPin = D8;
const int echoPin = D7;
float duration;
float distance;
float percent;

void setup() {
    Serial.begin(9600);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("....Starting....");
  lcd.setCursor(0,1);
  lcd.print("Please Wait...");
  
  pinMode(Connector,OUTPUT);
  Serial.begin(9600);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  
  while (WiFi.status() != WL_CONNECTED)
  {
    digitalWrite(Connector,1);
    Serial.print(".");
    delay(200);
    digitalWrite(Connector,0);
    Serial.print(".");
    delay(200);
    
  }
  
  Serial.println();
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());
  Serial.println();

  delay(2000);
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  Firebase.reconnectWiFi(true);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance= duration*0.034/2;
  if(distance>0.00)
  { 
      Serial.println(distance);
      percent=map(distance,31,2,0,100);
      if(percent<=0)percent=0;
      lcd.setCursor(0,1);
      lcd.setCursor(0,0);
      lcd.print("...Welcome to...");
      lcd.setCursor(0,1);
      lcd.print("Percent=");
      lcd.print(percent);
      lcd.print("%    ");
      Firebase.setFloat(firebaseData, "/WaterLevel/Percent",percent);
  }

  delay(300);
}
