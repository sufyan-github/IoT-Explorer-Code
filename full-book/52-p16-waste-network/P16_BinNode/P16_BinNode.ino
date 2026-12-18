// প্রকল্প P16 (অধ্যায় ৫২) – বিন-নোড: ভরা, গন্ধ, তাপ, ব্যবহার; কবে ভরবে; জরুরি-মান
// ট্যাব: sense.ino (মাপা) · logic.ino (হার, পূর্বাভাস, জরুরি-মান)
//        web.ino (Wi-Fi, JSON) · display.ino (পর্দা, আলো, বাজার, বোতাম)
// সংযোগ: HC-SR04 18/19 · MQ-135 33 · DHT11 4 · IR 36 · LED 25/26/27
//        বাজার 16 · বোতাম 17 · OLED 21/22
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DHT.h>
#include <Preferences.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"
#include "oled_art.h"

// ---- সেটিং (আমাদের বাছাই; তোমার বিন আর এলাকা দেখে বদলাও) ----
const float TOP_GAP = 5;                    // সেন্সরের এত কাছে ময়লা = ১০০%
const float VC = 5.0, DIVIDER = 2.0;        // MQ-135-এর হিসাব (অধ্যায় ৪১)
const float SMELL = 0.70;                   // Rs/R0 এর কম = দুর্গন্ধ
const float HOT_C = 45, WARM_C = 30;        // আগুনের সন্দেহ · গরম আবহাওয়া
const int LV_SOON = 60, LV_NOW = 85;        // জরুরি-মান: শিগগির নাও · এখনই নাও
const unsigned long SAMPLE_MS = 5000;       // প্রতি ৫ s মাপ
const unsigned long LOG_MS = 600000;        // প্রতি ১০ মিনিটে খাতায় এক বিন্দু
const int HIST_N = 36, FIT_N = 12;          // খাতা ৬ ঘণ্টা · রেখা শেষ ২ ঘণ্টার

// ---- পিন ----
const int TRIG_PIN = 18, ECHO_PIN = 19, GAS_PIN = 33, DHT_PIN = 4, IR_PIN = 36;
const int LED_R = 25, LED_G = 26, LED_Y = 27, BUZZER_PIN = 16, BUTTON_PIN = 17;

enum BinState { B_OK, B_SOON, B_NOW, B_FIRE, B_FAULT };
BinState state = B_OK;
float depthCm = 40, r0 = 1;                 // P16_BinSetup-এ মাপা
int binId = 1;
float fillPct = NAN, ratio = 1, tempC = NAN, rateH = 0, hoursToFull = -1;
int score = 0, uses = 0;
uint8_t hist[HIST_N];                       // প্রতি ১০ মিনিটের ভরা % (বৃত্তাকার)
int histCount = 0, histHead = 0;
unsigned long lastGood = 0, emptiedAt = 0;

DHT dht(DHT_PIN, DHT11);
Preferences prefs;
WebServer server(80);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ---- অন্য ট্যাবের ফাংশন ----
bool measureFill(); void readGas(); void readDht(); void countUse();
void logPoint(); void markEmptied(const char *why); void updateState();
void netBegin(); void displayBegin(); void drawScreen(); void outputs();
void handleButton();

void setup() {
  Serial.begin(115200);
  int outs[] = {TRIG_PIN, LED_R, LED_G, LED_Y, BUZZER_PIN};
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(ECHO_PIN, INPUT); pinMode(IR_PIN, INPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  dht.begin();
  prefs.begin("p16", true);                 // শুধু পড়া
  depthCm = prefs.getFloat("depth", 40);
  r0 = prefs.getFloat("r0", 1);
  binId = prefs.getInt("id", 1);
  prefs.end();
  displayBegin();
  netBegin();                               // Wi-Fi না পেলে নিজের নেটওয়ার্ক
  lastGood = emptiedAt = millis();
}

void loop() {
  unsigned long now = millis();
  static unsigned long tSample = 0, tLog = 0, tDraw = 0;
  server.handleClient();
  countUse();                               // বিনের মুখে IR: কতবার ময়লা ফেলা হলো
  if (now - tSample >= SAMPLE_MS) {
    tSample = now;
    if (measureFill()) lastGood = now;
    readGas(); readDht();
    updateState();
  }
  if (now - tLog >= LOG_MS) { tLog = now; logPoint(); }
  handleButton();
  outputs();
  if (now - tDraw >= 500) { tDraw = now; drawScreen(); }
}
