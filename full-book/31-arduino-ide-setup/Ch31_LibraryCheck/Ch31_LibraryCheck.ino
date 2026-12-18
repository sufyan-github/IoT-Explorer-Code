// অধ্যায় ৩১ – লাইব্রেরি-পরীক্ষা: এই বইয়ের সব লাইব্রেরি বসানো আছে কি?
// কম্পাইল হলেই প্রমাণ যে সব আছে; কোনোটি না থাকলে ত্রুটি-বার্তায় তার নাম আসবে
// সংযোগ: কোনো তার লাগবে না · Serial: 115200
#include <Wire.h>              // ESP32 core-এর সঙ্গে আসে
#include <WiFi.h>              // ESP32 core-এর সঙ্গে আসে
#include <Preferences.h>       // ESP32 core-এর সঙ্গে আসে
#include <Adafruit_GFX.h>      // Library Manager: "Adafruit GFX Library"
#include <Adafruit_SSD1306.h>  // Library Manager: "Adafruit SSD1306"
#include <DHT.h>               // Library Manager: "DHT sensor library" (Adafruit)
#include <ESP32Servo.h>        // Library Manager: "ESP32Servo"

Adafruit_SSD1306 oled(128, 64, &Wire, -1);   // OLED (অধ্যায় ২২)
DHT dht(4, DHT11);                           // DHT11 (অধ্যায় ১৪)
Servo servo;                                 // SG90 (অধ্যায় ২৪)

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\nসব লাইব্রেরি পাওয়া গেছে, কম্পাইল সফল ✔");
  Wire.begin(21, 22);
  Wire.beginTransmission(0x3C);                // ঠিকানায় "কেউ আছ?" (অধ্যায় ২২)
  bool hasOled = (Wire.endTransmission() == 0);
  if (hasOled) oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  Serial.printf("OLED (0x3C): %s\n", hasOled ? "পাওয়া গেছে" : "লাগানো নেই (ঠিক আছে)");
  uint64_t m = ESP.getEfuseMac();              // চিপে খোদাই করা MAC ঠিকানা
  uint8_t *b = (uint8_t *)&m;
  Serial.printf("চিপের MAC   : %02X:%02X:%02X:%02X:%02X:%02X\n",
                b[0], b[1], b[2], b[3], b[4], b[5]);
}

void loop() { }
