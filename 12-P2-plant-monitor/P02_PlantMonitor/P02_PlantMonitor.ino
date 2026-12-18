// প্রকল্প P2 (অধ্যায় ৩৭) – গাছের পর্যবেক্ষক: মূল ফাইল
// ট্যাব: sensors.ino (মাপ) · status.ino (সিদ্ধান্ত) · display.ino (OLED)
// সংযোগ: মাটি AO → 32, VCC → 14 · DHT11 → 4 · LDR AO → 34 · OLED SDA 21, SCL 22
//        RGB মডিউল R 25, G 26, B 27, − GND · বাজার 16 · বোতাম 17 ↔ GND
// আগে P02_SoilCalibrate চালিয়ে মাটির শুকনো-ভেজা মান রেখে নাও
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <Preferences.h>
#include "oled_art.h"

// ---- সেটিং: নিজের যন্ত্র অনুযায়ী বদলাও ----
const int LIGHT_DARK = 3800, LIGHT_BRIGHT = 300;   // LDR ক্যালিব্রেশন (অধ্যায় ১৫)
const int SUN_PCT = 70;                            // এর বেশি আলো = "রোদ" (মেপে বসাও)
const int NIGHT_PCT = 10;                          // এর কম আলো = রাত
const bool QUIET_AT_NIGHT = true;                  // রাতে বাজার চুপ

// ---- গাছের তালিকা (শুরুর মান; নিজের গাছ দেখে বদলাও) ----
struct Plant {
  const uint8_t *name; int nameW;                  // OLED-এ বাংলা নাম
  int waterAt, tooWet;                             // মাটি %: পানি দাও / বেশি ভেজা
  float tMin, tMax;                                // বাতাসের তাপমাত্রা, °C
  float sunMin, sunMax;                            // দিনে কত ঘণ্টা রোদ
};
const Plant PLANTS[] = {
  {W_TOMATO,  W_TOMATO_W,  40, 85, 15, 30, 6, 24},  // টমেটো: পুরো রোদ, ৩০ °C সীমা
  {W_LALSHAK, W_LALSHAK_W, 35, 85, 20, 38, 4, 24},  // লালশাক: গরমপ্রিয়
  {W_MONEY,   W_MONEY_W,   25, 80, 15, 32, 0, 6},   // মানিপ্ল্যান্ট: ছায়াপ্রিয়
};
const int N_PLANTS = sizeof(PLANTS) / sizeof(PLANTS[0]);

// ---- পিন (মাস্টার পিন-ম্যাপ) ----
const int SOIL_PIN = 32, SOIL_PWR = 14, DHT_PIN = 4, LDR_PIN = 34;
const int R_PIN = 25, G_PIN = 26, B_PIN = 27, BUZZER_PIN = 16, BUTTON_PIN = 17;

// ---- সবার ব্যবহারের মান ----
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT11);
Preferences prefs;
int dryRaw, wetRaw, plantIdx, page = 0;
int soilPct = -1;                                  // -১ মানে "এখনো মাপা হয়নি"
float tempC = NAN, hum = NAN, vpdKpa = NAN, lightPct = 0;
float sunToday = 0, sunYesterday = -1;             // -১ = পুরো দিন হয়নি
int waterings = 0;
unsigned long savedAt = 0;

enum Problem { FINE, DRY, WET, HOT, COLD, DIM, SUNNY };
Problem problem = FINE;

// ---- অন্য ট্যাবের ফাংশন (আগে ঘোষণা) ----
void readSoil(); void readDht(); void readLight();
Problem evaluate(); void showColor(); void buzzerUpdate();
void displayBegin(); void drawScreen();

bool due(unsigned long &last, unsigned long period) {
  if (millis() - last >= period) { last = millis(); return true; }
  return false;
}

enum Gesture { NONE, CLICK, LONG_PRESS };
Gesture readButton() {                             // অধ্যায় ৩৩: ছোট চাপ আর লম্বা চাপ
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
  Serial.begin(115200);
  pinMode(SOIL_PWR, OUTPUT);   digitalWrite(SOIL_PWR, LOW);
  pinMode(BUZZER_PIN, OUTPUT); digitalWrite(BUZZER_PIN, LOW);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  prefs.begin("p2soil", false);                    // ক্যালিব্রেশন প্রোগ্রামের রাখা মান
  dryRaw = prefs.getInt("dry", 3900);
  wetRaw = prefs.getInt("wet", 1500);
  plantIdx = prefs.getInt("plant", 0) % N_PLANTS;
  dht.begin();
  displayBegin();
  readSoil();                                      // শুরুতেই একবার মাটি মাপা
  Serial.printf("শুকনো=%d ভেজা=%d গাছ=%d\n", dryRaw, wetRaw, plantIdx);
  Serial.println("ms,soil,tempC,hum,vpd,light,sunToday,problem");   // CSV শিরোনাম
}

void loop() {
  static unsigned long tSoil = 0, tDht = 0, tLight = 0, tEval = 0, tDraw = 0, tLog = 0;
  if (due(tLight, 1000))  readLight();             // আলো, রোদের ঘণ্টা
  if (due(tDht, 2000))    readDht();
  if (due(tSoil, 60000))  readSoil();              // মাটি: মিনিটে একবার
  if (due(tEval, 1000))   problem = evaluate();

  Gesture g = readButton();
  if (g == CLICK) page = (page + 1) % 4;
  if (g == LONG_PRESS) {                           // লম্বা চাপ: পরের গাছ
    plantIdx = (plantIdx + 1) % N_PLANTS;
    prefs.putInt("plant", plantIdx);
    savedAt = millis(); page = 3;
  }
  showColor();
  buzzerUpdate();
  if (due(tDraw, 250)) drawScreen();
  if (due(tLog, 60000))
    Serial.printf("%lu,%d,%.1f,%.0f,%.2f,%.0f,%.2f,%d\n",
                  millis(), soilPct, tempC, hum, vpdKpa, lightPct, sunToday, problem);
}
