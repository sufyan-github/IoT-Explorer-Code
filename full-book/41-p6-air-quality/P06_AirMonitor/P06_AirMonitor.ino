// প্রকল্প P6 (অধ্যায় ৪১) – ঘরের বাতাসের মান-পর্যবেক্ষক: মূল ফাইল
// ট্যাব: sensor.ino (গ্যাস, DHT, ভিত্তি) · display.ino (OLED-এর তিন পাতা)
// সংযোগ: MQ-135 VCC → VIN, AO → ১০ kΩ/১০ kΩ বিভাজক → 33 · DHT11 → 4 · OLED 21/22
//        RGB মডিউল 25/26/27 · বাজার 16 · বোতাম 17 ↔ GND
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <Preferences.h>
#include "oled_art.h"

// ---- সেটিং ----
const float GOOD = 0.85, FAIR = 0.65, POOR = 0.45;   // Rs/R0-এর সীমা (আমাদের বাছাই)
const float GAP = 0.03;                    // স্তর বদলাতে এতটুকু বাড়তি পেরোতে হবে
const unsigned long WARMUP_MS = 180000;    // প্রতিবার চালুর পর ৩ মিনিট (অধ্যায় ১৮)
const unsigned long ALARM_AFTER = 60000;   // "খুব খারাপ" টানা ১ মিনিট হলে বাজার
const unsigned long ALARM_REPEAT = 600000; // তারপর ১০ মিনিটে একবারের বেশি নয়
const float VC = 5.0, DIVIDER = 2.0;       // মডিউলের সরবরাহ, বিভাজক (অধ্যায় ১৮)

// ---- পিন ----
const int GAS_PIN = 33, DHT_PIN = 4, BUZZER_PIN = 16, BUTTON_PIN = 17;
const int R_PIN = 25, G_PIN = 26, B_PIN = 27;

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT11);
Preferences prefs;
float r0Factor = 0;                        // পরিষ্কার বাতাসের ভিত্তি (০ = এখনো নেই)
float baseT = NAN, baseH = NAN;            // ভিত্তি নেওয়ার সময়ের তাপ-আর্দ্রতা
float ratio = 1, tempC = NAN, hum = NAN;
int level = 0, page = 0;                   // স্তর ০ ভালো … ৩ খুব খারাপ
uint8_t history[60];                       // শেষ ৬০ মিনিট, প্রতিটি ratio × ১০০
int histCount = 0;
unsigned long savedAt = 0, baseSince = 0;

// ---- অন্য ট্যাবের ফাংশন ----
float readRsFactor(); void readDht(); void captureBaseline(); void autoBaseline();
void displayBegin(); void drawWarmup(unsigned long left); void drawScreen();

enum Gesture { NONE, CLICK, LONG_PRESS };
Gesture readButton() {                     // অধ্যায় ৩৩
  static bool down = false, longSent = false;
  static unsigned long tDown = 0, tEdge = 0;
  bool now = digitalRead(BUTTON_PIN) == LOW;
  if (now != down && millis() - tEdge > 30) {
    tEdge = millis(); down = now;
    if (down) { tDown = millis(); longSent = false; }
    else if (!longSent) return CLICK;
  }
  if (down && !longSent && millis()-tDown > 800) { longSent = true; return LONG_PRESS; }
  return NONE;
}

void setColor(int r, int g, int b) {
  analogWrite(R_PIN, r); analogWrite(G_PIN, g); analogWrite(B_PIN, b);
}

int levelFor(float x) {                    // দুই দিকে ফাঁক রেখে স্তর (হিস্টেরেসিস)
  const float edge[3] = {GOOD, FAIR, POOR};
  int L = level;
  while (L < 3 && x < edge[L] - GAP) L++;          // খারাপের দিকে নামা
  while (L > 0 && x > edge[L - 1] + GAP) L--;      // ভালোর দিকে ওঠা
  return L;
}

void showLevelColor(unsigned long now) {   // সবুজ · হলুদ · কমলা · লাল (মিটমিট)
  const int col[4][3] = {{0, 160, 0}, {200, 140, 0}, {255, 60, 0}, {255, 0, 0}};
  if (level == 3 && (now / 400) % 2) { setColor(0, 0, 0); return; }
  setColor(col[level][0], col[level][1], col[level][2]);
}

void alarmCheck(unsigned long now) {       // টানা ১ মিনিট "খুব খারাপ": তিন বিপ
  static unsigned long since = 0, last = 0;
  if (level != 3) { since = 0; return; }
  if (since == 0) since = now;
  bool waited = last == 0 || now - last >= ALARM_REPEAT;
  if (now - since >= ALARM_AFTER && waited) {
    last = now;
    for (int i = 0; i < 3; i++) {
      digitalWrite(BUZZER_PIN, HIGH); delay(120);
      digitalWrite(BUZZER_PIN, LOW);  delay(120);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  dht.begin();
  displayBegin();
  prefs.begin("p6air", false);
  r0Factor = prefs.getFloat("r0", 0);      // আগে রাখা ভিত্তি থাকলে সেটিই
  baseT = prefs.getFloat("t", NAN); baseH = prefs.getFloat("h", NAN);
  Serial.println("seconds,ratio,level,tempC,hum");
}

void loop() {
  static unsigned long tGas = 0, tDht = 0, tHist = 0, tDraw = 0;
  unsigned long now = millis();

  if (now < WARMUP_MS) {                   // গরম হওয়া: নীল মিটমিট, উল্টো গোনা
    setColor(0, 0, (now / 500) % 2 ? 120 : 0);
    if (now - tDraw >= 250) { tDraw = now; drawWarmup((WARMUP_MS - now) / 1000); }
    return;
  }
  if (r0Factor == 0) captureBaseline();    // প্রথমবার: এখনকার বাতাসকেই ভিত্তি ধরা

  Gesture g = readButton();
  if (g == CLICK) page = (page + 1) % 3;
  if (g == LONG_PRESS) captureBaseline(); // "এখন বাতাস পরিষ্কার": নতুন ভিত্তি

  if (now - tGas >= 1000) {                // প্রতি সেকেন্ডে গ্যাস, EMA দিয়ে মসৃণ
    tGas = now;
    ratio = 0.2 * (readRsFactor() / r0Factor) + 0.8 * ratio;
    level = levelFor(ratio);
    autoBaseline();
  }
  if (now - tDht >= 2000) { tDht = now; readDht(); }
  if (now - tHist >= 60000) {              // প্রতি মিনিটে: ইতিহাস আর CSV
    tHist = now;
    memmove(history, history + 1, 59);
    history[59] = (uint8_t)constrain(ratio * 100, 0, 255);
    if (histCount < 60) histCount++;
    Serial.printf("%lu,%.3f,%d,%.1f,%.0f\n", now / 1000, ratio, level, tempC, hum);
  }

  showLevelColor(now);
  alarmCheck(now);

  if (now - tDraw >= 250) { tDraw = now; drawScreen(); }
}
