#include "FirebaseESP8266.h"
#include <ESP8266WiFi.h>

#define FIREBASE_HOST "iotmonitoring-668a0-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "zKGFa9oFvrrVrSyrswXekVlcBxo1xzUepwRwR4jq"
#define WIFI_SSID "Project"
#define WIFI_PASSWORD "12345678"

FirebaseData firebaseData,loadData;
FirebaseJson json;

int Connector=1;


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

  
  pinMode(1,INPUT_PULLUP);
  pinMode(3,INPUT_PULLUP);
  pinMode(0,OUTPUT);
  pinMode(2,OUTPUT);
  
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  Firebase.reconnectWiFi(true);
  Firebase.setString(firebaseData, "/Fire/pump","0");
}






int loadR(String field)
  {
    if (Firebase.getString(loadData, "/Fire/"+field))
    {
      return loadData.stringData().toInt();
    }
  }





void loop() {
  if(digitalRead(3)==0)
  {
    Firebase.setInt(firebaseData, "/Fire/SensorValue",!digitalRead(3)); 
  }
  digitalWrite(0,!digitalRead(3));
  digitalWrite(2,loadR("pump"));
  delay(300);
}
