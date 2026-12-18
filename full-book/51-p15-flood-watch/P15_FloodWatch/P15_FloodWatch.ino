// প্রকল্প P15 (অধ্যায় ৫১) – খালের পানি-প্রহরী: মূল ফাইল (সেটিং, অবস্থা, প্রধান লুপ)
// ট্যাব: level.ino (মাপা, ছাঁকা, বাড়ার হার) · alert.ino (আলো, বাজার, বোতাম, পর্দা)
//        cloud.ino (ThingSpeak, ইন্টারনেট থাকলে)
// সংযোগ: HC-SR04 18/19 (বিভাজক) · DHT11 4 · LED 25/26/27 · বাজার 16 · বোতাম 17 · OLED
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <DHT.h>
#include <Preferences.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"
#include "oled_art.h"

// ---- সেটিং: শূন্য-দাগ থেকে পানির উচ্চতা, সেমিতে (মডেলের মাপ; মাঠে বদলাও) ----
const float WARN_CM = 30, DANGER_CM = 45;   // সতর্কসীমা, বিপদসীমা
const float HYST_CM = 2;                    // ফেরার ফাঁক
const float FAST_CM_H = 20;                 // ঘণ্টায় এর বেশি বাড়লে "দ্রুত বাড়ছে"
const unsigned long SAMPLE_MS = 10000;      // প্রতি ১০ s মাপ
const unsigned long LOG_MS = 300000;        // প্রতি ৫ মিনিটে খাতায় এক বিন্দু
const int HIST_N = 72;                      // ৭২ × ৫ মিনিট = ৬ ঘণ্টা
const unsigned long MUTE_MS = 900000;       // বোতামে বাজার ১৫ মিনিট চুপ
const unsigned long SEND_MS = 300000;       // স্বাভাবিক অবস্থায় ৫ মিনিটে একবার পাঠাও

// ---- পিন ----
const int TRIG_PIN = 18, ECHO_PIN = 19, DHT_PIN = 4;
const int LED_R = 25, LED_G = 26, LED_Y = 27, BUZZER_PIN = 16, BUTTON_PIN = 17;

enum State { S_SAFE, S_WATCH, S_DANGER, S_FAULT };
State state = S_SAFE;
float mountCm = 100, levelCm = NAN, tempC = NAN, rateCmH = 0;
int16_t hist[HIST_N];                       // ×১০ করে, বৃত্তাকার (অধ্যায় ৪৬)
int histCount = 0, histHead = 0;
unsigned long lastGood = 0, mutedUntil = 0, lastSend = 0;
bool needSend = false;

DHT dht(DHT_PIN, DHT11);
Preferences prefs;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ---- অন্য ট্যাবের ফাংশন ----
bool measureLevel(); void logPoint(); void updateState(); void outputs();
void displayBegin(); void drawScreen(); void handleButton(); bool sendCloud();

void setup() {
  Serial.begin(115200);
  int outs[] = {TRIG_PIN, LED_R, LED_G, LED_Y, BUZZER_PIN};
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(ECHO_PIN, INPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  dht.begin();
  prefs.begin("p15", true);                 // P15_LevelCheck-এ মাপা উচ্চতা
  mountCm = prefs.getFloat("mount", 100);
  displayBegin();
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);     // অপেক্ষা নয়: সতর্কতা Wi-Fi-র ওপর নির্ভর নয়
}

void loop() {
  unsigned long now = millis();
  static unsigned long tSample = 0, tLog = 0, tDraw = 0;
  if (now - tSample >= SAMPLE_MS) {
    tSample = now;
    tempC = dht.readTemperature();
    if (measureLevel()) lastGood = now;
    updateState();                          // অবস্থা বদলালে needSend = true
  }
  if (now - tLog >= LOG_MS) { tLog = now; logPoint(); }
  handleButton();
  outputs();                                // আলো আর বাজার: প্রতি পাকে
  if (now - tDraw >= 500) { tDraw = now; drawScreen(); }
  bool due = (needSend && now - lastSend >= 20000) || now - lastSend >= SEND_MS;
  if (due && WiFi.status() == WL_CONNECTED) {   // আবার চেষ্টা অন্তত ২০ s পরে
    lastSend = now;
    needSend = !sendCloud();                // ব্যর্থ হলে পরে আবার
  }
}
