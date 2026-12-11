#include <ESP8266WebServer.h>

String APSSID="MyRobotics";
String APPSK="12345678";

ESP8266WebServer server(80);
String Data;

void setup() {
     pinMode(0, OUTPUT);
     pinMode(1, OUTPUT);
     pinMode(2, OUTPUT);
     pinMode(3, OUTPUT);

  WiFi.softAP(APSSID, APPSK);

  IPAddress myIP = WiFi.softAPIP();
  server.begin();
  server.onNotFound([](){
  Data=server.uri();
  server.send(200,"text/plain",Data);
});

}


void loop() {
  
  server.handleClient();
    if(Data.equals("/1")){ //192.168.4.1/1
      digitalWrite(1,LOW);
      }
    else if(Data.equals("/11")){ //192.168.4.1/11
      digitalWrite(1,HIGH);
      }

  }
