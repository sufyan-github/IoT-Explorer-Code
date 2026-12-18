// প্রকল্প P3 (অধ্যায় ৩৮) – স্বয়ংক্রিয় সেচ: মূল ফাইল
// ট্যাব: soil.ino (মাপ) · control.ino (স্টেট মেশিন, পাম্প) · display.ino (OLED)
// সংযোগ: মাটি AO → 32, VCC → 14 · রিলে IN → 23 · বাজার 16 · বোতাম 17 · OLED 21/22
// আগে: P02_SoilCalibrate (শুকনো-ভেজা) আর P03_PumpTest (প্রবাহ) চালিয়ে মান রাখো
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
#include "oled_art.h"

// ---- সেটিং ----
const int START_BELOW = 35;                // মাটি এর নিচে নামলে সেচ শুরু (%)
const int STOP_AT = 60;                    // এতে পৌঁছালে থামো (%)
const unsigned long DOSE_MS = 3000;        // এক দফায় পাম্প কত ms
const unsigned long SOAK_MS = 120000;      // দফার পর পানি ছড়ানোর অপেক্ষা
const int MAX_DOSES = 5;                   // এক চক্রে সর্বোচ্চ দফা
const int NO_RISE_DOSES = 3, NO_RISE_PCT = 5;   // ৩ দফায় ৫%-ও না বাড়লে: সমস্যা
const int DAY_LIMIT_ML = 1000;             // দিনে সর্বোচ্চ পানি
const unsigned long PUMP_MAX_MS = 10000;   // যেকোনো অবস্থায় পাম্প এর বেশি নয়
const int SENSOR_MAX = 4090;               // এর বেশি = প্রোব মাটির বাইরে/তার খোলা
const bool RELAY_ACTIVE_HIGH = true;       // কিটের রিলে, জাম্পার H

// ---- পিন (মাস্টার পিন-ম্যাপ) ----
const int SOIL_PIN = 32, SOIL_PWR = 14, RELAY_PIN = 23;
const int BUZZER_PIN = 16, BUTTON_PIN = 17;

// ---- অবস্থা ----
enum State { IDLE, DOSING, SOAKING, PAUSED, FAULT };
enum Fault { NO_FAULT, NO_RISE, SENSOR, DAY_LIMIT, PUMP_TOO_LONG };
State state = IDLE;
Fault fault = NO_FAULT;
unsigned long tState = 0;                  // এই অবস্থায় কখন ঢুকেছি

// ---- সবার মান ----
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Preferences prefs;
int dryRaw, wetRaw, soilPct = -1, lastRaw = 0;
int doses = 0, cycleStartPct = 0;
float flowMlPerS, mlToday = 0;
bool pumpIsOn = false;
unsigned long pumpSince = 0;

// ---- অন্য ট্যাবের ফাংশন ----
bool readSoil(); void pumpSet(bool on); void control();
void goTo(State s); void raiseFault(Fault f);
void displayBegin(); void drawScreen();

bool due(unsigned long &last, unsigned long period) {
  if (millis() - last >= period) { last = millis(); return true; }
  return false;
}

enum Gesture { NONE, CLICK, LONG_PRESS };
Gesture readButton() {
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

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  pumpSet(false);                          // সবার আগে: পাম্প বন্ধ
  pinMode(SOIL_PWR, OUTPUT);   digitalWrite(SOIL_PWR, LOW);
  pinMode(BUZZER_PIN, OUTPUT); digitalWrite(BUZZER_PIN, LOW);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  prefs.begin("p2soil", true);             // P2-এর ক্যালিব্রেশন (শুধু পড়া)
  dryRaw = prefs.getInt("dry", 3900);
  wetRaw = prefs.getInt("wet", 1500);
  prefs.end();
  prefs.begin("p3", true);                 // P03_PumpTest-এর মাপা প্রবাহ
  flowMlPerS = prefs.getFloat("flow", 20); // না মাপলে ধরে নাও ২০ মিলি/সেকেন্ড
  prefs.end();
  displayBegin();
  Serial.println("ms,event,soil,doses,mlToday");   // ঘটনার CSV
  if (!readSoil()) raiseFault(SENSOR);
  tState = millis();
}

void loop() {
  static unsigned long tDay = 0, tDraw = 0;
  Gesture g = readButton();
  if (g == CLICK && state == IDLE && soilPct < STOP_AT) {   // হাতে এক দফা
    cycleStartPct = soilPct; doses = 0; goTo(DOSING);
  }
  if (g == LONG_PRESS) {                   // বিরতি ↔ চালু; সমস্যা দেখে মুছে ফেলা
    if (state == PAUSED || state == FAULT) { fault = NO_FAULT; goTo(IDLE); }
    else goTo(PAUSED);
  }
  control();                               // স্টেট মেশিন (control.ino)
  if (due(tDay, 24UL * 3600 * 1000)) {     // প্রতি ২৪ ঘণ্টায় দিনের হিসাব নতুন
    mlToday = 0;
    if (fault == DAY_LIMIT) { fault = NO_FAULT; goTo(IDLE); }
  }
  if (due(tDraw, 250)) drawScreen();
}
