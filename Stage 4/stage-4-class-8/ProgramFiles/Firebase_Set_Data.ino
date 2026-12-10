#include "FirebaseESP8266.h"
#include <ESP8266WiFi.h>

#define FIREBASE_HOST "iotmonitoring-668a0-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "zKGFa9oFvrrVrSyrswXekVlcBxo1xzUepwRwR4jq"
#define WIFI_SSID "Project"
#define WIFI_PASSWORD "12345678"

FirebaseData firebaseData,loadData;
FirebaseJson json;

int Connector=D4;
void setup() {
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
  Firebase.setString(firebaseData, "/Trial/Data","Hellow");
  delay(1000);
}
