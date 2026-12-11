#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

int LED=1;
int BtnLU=3;
int BtnLD=1;
int BtnRU=0;
int BtnRD=2;//

const char* ssid ="EasyComMini";
const char* password ="12345678";
void setup() {

    pinMode(LED,OUTPUT);
    pinMode(BtnLU,OUTPUT);
    pinMode(BtnLD,OUTPUT);
    pinMode(BtnRU,OUTPUT);
    pinMode(BtnRD,OUTPUT);
    digitalWrite(BtnLU,1);digitalWrite(BtnLD,1);digitalWrite(BtnRU,1);digitalWrite(BtnRD,1);
      WiFi.mode(WIFI_STA);
      WiFi.disconnect(true);
    WiFi.begin(ssid,password);
    while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(BtnLU,0);delay(50);digitalWrite(BtnLD,0);delay(50);
    digitalWrite(BtnRU,0);delay(50);digitalWrite(BtnRD,0);delay(50);
    digitalWrite(BtnLU,1);delay(50);digitalWrite(BtnLD,1);delay(50);
    digitalWrite(BtnRU,1);delay(50);digitalWrite(BtnRD,1);delay(50);
    }
    pinMode(BtnLU,INPUT_PULLUP);
    pinMode(BtnLD,INPUT_PULLUP);
    pinMode(BtnRU,INPUT_PULLUP);
    pinMode(BtnRD,INPUT_PULLUP);
    delay(100);
    

}

void loop() {
    // wait for WiFi connection
    while (WiFi.status() != WL_CONNECTED) {
      ESP.restart();
    }

    HTTPClient http;

        if(digitalRead(BtnLU) == 0)
        {
        http.begin("http://192.168.4.1/11");
        int httpCode = http.GET();
        http.end();
        } 
        else if(digitalRead(BtnLU) == 1)
        {
        http.begin("http://192.168.4.1/1");
        int httpCode = http.GET();
        http.end();
        } 

        
        
        if(digitalRead(BtnLD) == 0)
        {
        http.begin("http://192.168.4.1/12");
        int httpCode = http.GET();
        http.end();
        }

        else if(digitalRead(BtnLD) == 1)
        {
        http.begin("http://192.168.4.1/2");
        int httpCode = http.GET();
        http.end();
        }

        
        if(digitalRead(BtnRU) == 0)
        {
        http.begin("http://192.168.4.1/13");
        int httpCode = http.GET();
        http.end();
        }

        else if(digitalRead(BtnRU) == 1)
        {
        http.begin("http://192.168.4.1/3");
        int httpCode = http.GET();
        http.end();
        }

        
        if(digitalRead(BtnRD) == 0)
        {
        http.begin("http://192.168.4.1/14");
        int httpCode = http.GET();
        http.end();
        } 

        if(digitalRead(BtnRD) == 1)
        {
        http.begin("http://192.168.4.1/4");
        int httpCode = http.GET();
        http.end();
        } 
}
