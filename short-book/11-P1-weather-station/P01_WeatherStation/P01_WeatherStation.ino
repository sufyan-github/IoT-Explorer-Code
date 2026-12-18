// প্রকল্প P1 (অধ্যায় ৩৬) – স্মার্ট আবহাওয়া কেন্দ্র: মূল ফাইল (সেটিং, সময়সূচি)
// ট্যাব: sensors.ino (মাপ ও হিসাব) · display.ino (OLED) · network.ino (Wi-Fi, ওয়েব, ক্লাউড)
// সংযোগ: DHT11 → 4 · LDR AO → 34 · বৃষ্টি AO → 35, VCC → 14 · OLED SDA 21, SCL 22
//        বোতাম 17 ↔ GND · লাল LED 25 (২২০ Ω) · secrets.h আর oled_art.h একই ফোল্ডারে
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include "time.h"
#include "secrets.h"
#include "oled_art.h"

// ---- সেটিং: নিজের যন্ত্র অনুযায়ী বদলাও ----
const bool USE_CLOUD = false;                    // ThingSpeak-এ পাঠাব? (secrets.h-এ চাবি)
const int  LIGHT_DARK = 3800, LIGHT_BRIGHT = 300;  // LDR ক্যালিব্রেশন (অধ্যায় ১৫)
const int  RAIN_DRY = 4095, RAIN_WET = 1200;       // বৃষ্টি-বোর্ড ক্যালিব্রেশন (অধ্যায় ১৬)
const unsigned long CLOUD_MS = 60000;            // প্রতি মিনিটে একবার ক্লাউডে

// ---- পিন (মাস্টার পিন-ম্যাপ) ----
const int DHT_PIN = 4, LDR_PIN = 34, RAIN_PIN = 35, RAIN_PWR = 14;
const int BUTTON_PIN = 17, ALERT_LED = 25;
// ---- সবার ব্যবহারের মান ----
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT11);
WebServer server(80);
float tempC = NAN, hum = NAN, feelsC = NAN, dewC = NAN;   // শেষ ভালো মান
float lightPct = 0;
int rainPct = 0;
int dhtErrors = 0, page = 0;

// ---- অন্য ট্যাবের ফাংশন (আগে ঘোষণা) ----
void readDht(); void readLight(); void readRain();
const char *heatLevel(float hi);
void displayBegin(); void drawScreen();
void netBegin(); void netLoop(); void cloudSend();

bool due(unsigned long &last, unsigned long period) {      // অধ্যায় ৩২-এর timeFor()
  if (millis() - last >= period) { last = millis(); return true; }
  return false;
}

bool justPressed() {                                       // অধ্যায় ৩২-এর অপেক্ষাহীন বোতাম
  static int stable = HIGH, lastRead = HIGH;
  static unsigned long tChange = 0;
  int r = digitalRead(BUTTON_PIN);
  if (r != lastRead) { lastRead = r; tChange = millis(); }
  if (millis() - tChange > 30 && r != stable) { stable = r; return stable == LOW; }
  return false;
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(ALERT_LED, OUTPUT);
  pinMode(RAIN_PWR, OUTPUT);
  digitalWrite(RAIN_PWR, LOW);
  dht.begin();
  displayBegin();
  netBegin();                                              // Wi-Fi, সময়, ওয়েব-সার্ভার
}

void loop() {
  static unsigned long tDht = 0, tLight = 0, tRain = 0, tDraw = 0, tCloud = 0, tLog = 0;
  netLoop();                                               // ওয়েবের অনুরোধ সামলানো
  if (due(tLight, 500))   readLight();
  if (due(tDht, 2000))    readDht();
  if (due(tRain, 10000))  readRain();
  if (justPressed()) page = (page + 1) % 4;
  if (due(tDraw, 250))    drawScreen();
  digitalWrite(ALERT_LED, !isnan(feelsC) && feelsC >= 39);   // NWS "বিপদ" স্তরে সতর্কবাতি
  if (due(tLog, 10000))
    Serial.printf("%.1fC (অনুভূত %.1f) %.0f%% শিশিরাঙ্ক %.1f · আলো %.0f%% · বৃষ্টি %d%%\n",
                  tempC, feelsC, hum, dewC, lightPct, rainPct);
  if (USE_CLOUD && due(tCloud, CLOUD_MS)) cloudSend();
}
