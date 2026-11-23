#include <LiquidCrystal_I2C.h>
#include <IRremote.hpp>

LiquidCrystal_I2C lcd(0x27, 16, 2);
const int IR_RECEIVE_PIN = 5;

const int LAMP_PIN = A2; // Relay 1 (Lamp)
const int FAN_PIN  = A3; // Relay 2 (Fan)

// রিমোট বাটন HEX কোড (আপনার চার্ট অনুযায়ী)
const String BTN_LAMP_ON  = "5";   // Up Arrow
const String BTN_LAMP_OFF = "1b";  // Down Arrow
const String BTN_FAN_ON   = "7";   // Left Arrow
const String BTN_FAN_OFF  = "9";   // Right Arrow

const String BTN_SETUP    = "a";   // SETUP বাটন (Time Set Mode)
const String BTN_ENTER    = "8";   // ENTER বাটন (Save Time)
const String BTN_UP       = "c";   // VOL+ বাটন (সময় বাড়ানো +)
const String BTN_DOWN     = "1a";  // REPEAT বাটন (সময় কমানো -)

// ঘড়ির ভেরিয়েবল (24-hour ফরম্যাটে হিসাব হবে, ডিসপ্লেতে 12-hour AM/PM দেখাবে)
int hours = 5;    // শুরুতে সকাল ৫:০০ টা
int minutes = 0;
int seconds = 0;

// 0 = Normal Clock, 1 = Set Hour, 2 = Set Minute
int setMode = 0; 
unsigned long previousMillis = 0;

void setup() {
  pinMode(LAMP_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(LAMP_PIN, LOW);
  digitalWrite(FAN_PIN, LOW);

  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("...Hate Toiri...");
  lcd.setCursor(0, 1);
  lcd.print(" hatetoiri.top");
  delay(3000);

  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("Lamp=Off Fan=Off");
  displayClock();

  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {
  // ১. স্বাভাবিক মোডে (setMode == 0) প্রতি ১ সেকেন্ড পরপর ঘড়ি চলবে
  if (setMode == 0) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= 1000) {
      previousMillis = currentMillis;
      tickSecond();
      displayClock();
    }
  }

  // ২. রিমোট সিগন্যাল চেক
  if (IrReceiver.decode()) {
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
      String ir = String(IrReceiver.decodedIRData.command, HEX);
      ir.toLowerCase();
      Serial.println(ir);

      // --- লাইট ও ফ্যান কন্ট্রোল (সবসময় কাজ করবে) ---
      if (ir == BTN_LAMP_ON) {
        digitalWrite(LAMP_PIN, HIGH);
        lcd.setCursor(0, 1);
        lcd.print("Lamp=On  ");
      } 
      else if (ir == BTN_LAMP_OFF) {
        digitalWrite(LAMP_PIN, LOW);
        lcd.setCursor(0, 1);
        lcd.print("Lamp=Off ");
      } 
      else if (ir == BTN_FAN_ON) {
        digitalWrite(FAN_PIN, HIGH);
        lcd.setCursor(9, 1);
        lcd.print("Fan=On ");
      } 
      else if (ir == BTN_FAN_OFF) {
        digitalWrite(FAN_PIN, LOW);
        lcd.setCursor(9, 1);
        lcd.print("Fan=Off");
      }

      // --- ঘড়ির সময় সেট করার লজিক ---
      else if (ir == BTN_SETUP) {
        setMode++;
        if (setMode > 2) {
          setMode = 0; // সেভ হয়ে নরমাল মোডে ফিরবে
          seconds = 0;
          previousMillis = millis();
        }
        displayClock();
      }
      else if (ir == BTN_ENTER && setMode != 0) {
        setMode = 0; // সরাসরি সেভ
        seconds = 0;
        previousMillis = millis();
        displayClock();
      }
      else if (ir == BTN_UP && setMode != 0) {
        if (setMode == 1) {
          hours = (hours + 1) % 24;
        } else if (setMode == 2) {
          minutes = (minutes + 1) % 60;
        }
        displayClock();
      }
      else if (ir == BTN_DOWN && setMode != 0) {
        if (setMode == 1) {
          hours = (hours - 1 + 24) % 24;
        } else if (setMode == 2) {
          minutes = (minutes - 1 + 60) % 60;
        }
        displayClock();
      }
    }
    delay(100);
    IrReceiver.resume();
  }
}

void tickSecond() {
  seconds++;
  if (seconds >= 60) {
    seconds = 0;
    minutes++;
    if (minutes >= 60) {
      minutes = 0;
      hours++;
      if (hours >= 24) {
        hours = 0;
      }
    }
  }
}

void displayClock() {
  int displayHour = hours;
  String session = "am";

  if (displayHour == 0) {
    displayHour = 12;
  } else if (displayHour == 12) {
    session = "pm";
  } else if (displayHour > 12) {
    displayHour = displayHour - 12;
    session = "pm";
  }

  lcd.setCursor(0, 0);
  
  // বাম পাশে মোড ইন্ডিকেটর দেখাবে
  if (setMode == 0) {
    lcd.print("Time: ");
  } else if (setMode == 1) {
    lcd.print("SetHR:"); // ঘণ্টা সেট হচ্ছে বোঝাবে
  } else if (setMode == 2) {
    lcd.print("SetMN:"); // মিনিট সেট হচ্ছে বোঝাবে
  }

  if (displayHour < 10) lcd.print(" ");
  lcd.print(displayHour);
  lcd.print(":");
  if (minutes < 10) lcd.print("0");
  lcd.print(minutes);
  lcd.print(":");
  if (seconds < 10) lcd.print("0");
  lcd.print(seconds);
  lcd.print(session);
}

