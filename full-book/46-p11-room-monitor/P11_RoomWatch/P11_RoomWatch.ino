// প্রকল্প P11 (অধ্যায় ৪৬) – ঘরের আর্দ্রতা-তাপ প্রহরী: সেটিং, স্তর, সতর্কতা
// ট্যাব: sensor.ino (DHT11, ২৪ ঘণ্টার ইতিহাস) · web.ino (ড্যাশবোর্ড) · display.ino
// সংযোগ: DHT11 → 4 · OLED 21/22 · LED লাল 25, সবুজ 26, হলুদ 27 · বাজার 16 · বোতাম 17
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"
#include "oled_art.h"

// ---- সেটিং: ওয়েবপাতা থেকে বদলানো যায়, স্থায়ী মেমোরিতে থাকে ----
float warnH = 60, alarmH = 70, alarmT = 35;     // সতর্ক %, বিপদ %, বিপদ °C
const float HYST = 3;                         // ফেরার ফাঁক: সীমার ৩ নিচে নামলে তবে
const float RISK_H = 65;                      // এর ওপরে ছত্রাক জন্মাতে পারে
const unsigned long READ_MS = 5000;           // প্রতি ৫ s মাপ
const unsigned long LOG_MS = 300000;          // প্রতি ৫ মিনিটে ইতিহাসে এক বিন্দু
const int HIST_N = 288;                       // ২৮৮ × ৫ মিনিট = ২৪ ঘণ্টা
const unsigned long MUTE_MS = 3600000;        // বোতামে বাজার ১ ঘণ্টা চুপ

// ---- পিন ----
const int DHT_PIN = 4, LED_R = 25, LED_G = 26, LED_Y = 27, BUZZER_PIN = 16;
const int BUTTON_PIN = 17;

enum Level { LV_OK, LV_WARN, LV_ALARM };
Level level = LV_OK;
DHT dht(DHT_PIN, DHT11);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
WebServer server(80);
Preferences prefs;
float tempC = NAN, hum = NAN, hOffset = 0;
int16_t histT[HIST_N], histH[HIST_N];        // ×১০ করে রাখা (২ বাইট করে)
int histCount = 0, histHead = 0, dhtErrors = 0;
unsigned long mutedUntil = 0, lastGood = 0;    // শেষ ভালো মাপের সময়

// ---- অন্য ট্যাবের ফাংশন ----
void sensorBegin(); bool readSensor(); void addSample(); void logPoint();
int histIndex(int i); int riskMinutes();
void netBegin(); void netLoop(); void displayBegin(); void drawScreen();

void loadSettings() {
  warnH = prefs.getFloat("warnH", 60);
  alarmH = prefs.getFloat("alarmH", 70);
  alarmT = prefs.getFloat("alarmT", 35);
}

Level evaluate(float t, float h) {            // উঠতে সীমায়, নামতে সীমা − HYST
  float dropA = (level == LV_ALARM) ? HYST : 0;
  if (h >= alarmH - dropA || t >= alarmT - dropA) return LV_ALARM;
  float dropW = (level >= LV_WARN) ? HYST : 0;
  if (h >= warnH - dropW) return LV_WARN;
  return LV_OK;
}

void setup() {
  Serial.begin(115200);
  int outs[] = {LED_R, LED_G, LED_Y, BUZZER_PIN};
  for (int p : outs) pinMode(p, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  prefs.begin("p11", false);
  loadSettings();
  sensorBegin();
  displayBegin();
  netBegin();
}

void loop() {
  unsigned long now = millis();
  netLoop();
  static unsigned long tRead = 0, tLog = 0;
  if (now - tRead >= READ_MS) {
    tRead = now;
    if (readSensor()) {
      addSample();
      Level nl = evaluate(tempC, hum);
      if (nl != level)
        Serial.printf("স্তর %d → %d (%.1f °C, %.0f%%)\n", level, nl, tempC, hum);
      if (nl == LV_OK) mutedUntil = 0;           // ঠিক হলে চুপ থাকাও শেষ
      level = nl;
    }
  }
  if (now - tLog >= LOG_MS) { tLog = now; logPoint(); }

  // বোতাম: বিপদে ছোট চাপ = বাজার ১ ঘণ্টা চুপ (আলো জ্বলতেই থাকে)
  static bool lastBtn = HIGH;
  bool btn = digitalRead(BUTTON_PIN);
  if (lastBtn == HIGH && btn == LOW && level == LV_ALARM) mutedUntil = now + MUTE_MS;
  lastBtn = btn;
  bool muted = mutedUntil && now < mutedUntil;

  bool stale = now - lastGood > 60000;       // ১ মিনিট ভালো মাপ নেই: সেন্সরের সমস্যা
  if (stale) { tempC = hum = NAN; }
  digitalWrite(LED_G, !stale && level == LV_OK);
  digitalWrite(LED_Y, stale ? (now / 500) % 2 : level == LV_WARN);
  digitalWrite(LED_R, !stale && level == LV_ALARM);
  bool beep = !stale && level == LV_ALARM && !muted && (now % 2000) < 200;
  digitalWrite(BUZZER_PIN, beep);              // প্রতি ২ s-এ ০.২ s বিপ

  static unsigned long tDraw = 0;
  if (now - tDraw >= 500) { tDraw = now; drawScreen(); }
}
