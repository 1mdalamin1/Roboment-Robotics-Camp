#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11_PIN 2

#include "FirebaseESP8266.h"
#include <ESP8266WiFi.h>

#define FIREBASE_HOST "iotmonitoring-668a0-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "zKGFa9oFvrrVrSyrswXekVlcBxo1xzUepwRwR4jq"
#define WIFI_SSID "Project"
#define WIFI_PASSWORD "12345678"

FirebaseData firebaseData,loadData;
FirebaseJson json;

int Connector=1;
String sensorData;


void setup() {
  pinMode(Connector,OUTPUT);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  while (WiFi.status() != WL_CONNECTED)
  {
    digitalWrite(Connector,1);
    delay(200);
    digitalWrite(Connector,0);
    delay(200);
    
  }
  delay(2000);
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  Firebase.reconnectWiFi(true);
}

void loop() {
  DHT.read(DHT11_PIN);
  sensorData +=DHT.temperature;
  sensorData +="_";
  sensorData +=DHT.humidity;
      Firebase.setString(firebaseData, "/Weather/Data",sensorData);
      sensorData="";
  delay(300);
}
