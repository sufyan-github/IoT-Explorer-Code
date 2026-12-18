// প্রকল্প P12 (অধ্যায় ৪৭) – স্মার্ট হোম: মূল ফাইল (সেটিং, যন্ত্র, ঘটনার খাতা)
// ট্যাব: rules.ino (নিয়ম আর মোড) · web.ino (ফোনে নিয়ন্ত্রণ) · display.ino (OLED)
// সংযোগ: PIR 39 · DHT11 4 · রিলে 23 (পাখা) · সার্ভো 13 (দরজা) · LED 25/26/27
//        বাজার 16 · বোতাম 17 · OLED 21/22 · রিলের ভারে শুধু ৫ V (অধ্যায় ২৫)
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <DHT.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"
#include "oled_art.h"

// ---- সেটিং ----
const unsigned long LIGHT_HOLD_MS = 120000;  // শেষ নড়াচড়ার ২ মিনিট পর বাতি বন্ধ
const float FAN_ON_C = 30, FAN_OFF_C = 28;   // পাখা: ৩০-এ চালু, ২৮-এ বন্ধ
const unsigned long OVERRIDE_MS = 1800000;   // হাতের আদেশ ৩০ মিনিট, তারপর নিজে
const unsigned long EXIT_MS = 60000;    // "বাইরে"-র পর ৬০ s: বের হওয়া, PIR স্থির
const int NIGHT_DUTY = 40;                   // রাতে বাতি মৃদু (০–২৫৫)
const int DOOR_OPEN = 90, DOOR_CLOSED = 0;   // সার্ভোর কোণ
const float LIGHT_W = 10, FAN_W = 60;        // আসল বাতি-পাখার গায়ে লেখা ওয়াট

// ---- পিন ----
const int PIR_PIN = 39, DHT_PIN = 4, RELAY_PIN = 23, SERVO_PIN = 13;
const int LED_ALERT = 25, LED_HOME = 26, LED_LIGHT = 27;
const int BUZZER_PIN = 16, BUTTON_PIN = 17;

enum Mode { M_HOME, M_NIGHT, M_AWAY };
enum Cmd { C_AUTO, C_ON, C_OFF };            // প্রতিটি যন্ত্রের আদেশ

struct Device {                              // বাতি আর পাখা: একই কাঠামো
  const char *name;
  Cmd cmd;                                   // নিজে চলবে, নাকি হাতে চালু/বন্ধ
  unsigned long cmdAt;                       // হাতের আদেশ কখন এসেছিল
  bool on;                                   // এখন চালু?
  unsigned long onMs, onSince;               // মোট চালু সময়ের হিসাব
};
Device light = {"light", C_AUTO, 0, false, 0, 0};
Device fan = {"fan", C_AUTO, 0, false, 0, 0};

Mode mode = M_HOME;
bool doorOpen = false;
float tempC = NAN;
unsigned long lastMotion = 0, armAt = 0, alertUntil = 0;

struct Event { unsigned long t; char what[16]; };   // শেষ ৮টি ঘটনা
Event events[8];
int evCount = 0;

DHT dht(DHT_PIN, DHT11);
Servo door;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
WebServer server(80);
Preferences prefs;

// ---- অন্য ট্যাবের ফাংশন ----
void readInputs(); void applyOutputs(); void setMode(Mode m); void setDoor(bool open);
void command(Device &d, Cmd c); void netBegin(); void netLoop();
void displayBegin(); void drawScreen(); char readPress();

void logEvent(const char *what) {            // ঘটনার খাতা: সবচেয়ে পুরোনোটি বাদ
  Event &e = events[evCount % 8];
  e.t = millis();
  strncpy(e.what, what, sizeof(e.what) - 1); e.what[sizeof(e.what) - 1] = 0;
  evCount++;
  Serial.printf("[%lu s] %s\n", e.t / 1000, what);
}

void setup() {
  Serial.begin(115200);
  int outs[] = {RELAY_PIN, LED_ALERT, LED_HOME, LED_LIGHT, BUZZER_PIN};
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(PIR_PIN, INPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  dht.begin();
  door.setPeriodHertz(50);
  door.attach(SERVO_PIN, 500, 2400);
  door.write(DOOR_CLOSED);
  prefs.begin("p12", false);
  setMode((Mode)prefs.getInt("mode", M_HOME));   // বিদ্যুৎ ফিরলে আগের মোড
  displayBegin();
  netBegin();
}

void loop() {
  netLoop();
  readInputs();
  char p = readPress();                       // বোতাম: Wi-Fi ছাড়াও নিয়ন্ত্রণ
  if (p == 'S') {
    if (millis() < alertUntil) { alertUntil = 0; logEvent("alert off"); }
    else command(light, light.on ? C_OFF : C_ON);
  }
  if (p == 'L') setMode((Mode)((mode + 1) % 3));  // লম্বা চাপ: পরের মোড
  applyOutputs();
  static unsigned long tDraw = 0;
  if (millis() - tDraw >= 300) { tDraw = millis(); drawScreen(); }
}
