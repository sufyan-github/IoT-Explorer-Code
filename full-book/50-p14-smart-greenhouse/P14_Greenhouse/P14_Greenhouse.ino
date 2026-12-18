// প্রকল্প P14 (অধ্যায় ৫০) – স্মার্ট গ্রিনহাউস: মূল ফাইল (সেটিং, মাপা, সিদ্ধান্ত)
// ট্যাব: control.ino (জানালা, পাখা, অগ্রাধিকার) · display.ino (OLED, LED, বাজার)
// সংযোগ: DHT11 4 · LDR 34 · মাটি AO 32, VCC ← 14 · সার্ভো 13 · রিলে 23 → ৫ V পাখা
//        LED লাল 25, সবুজ 26, হলুদ 27 · বাজার 16 · বোতাম 17 · OLED 21/22
#include <DHT.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "oled_art.h"

// ---- সেটিং (ফসল অনুযায়ী বদলাও; টমেটোর উদাহরণ) ----
const float T_OPEN = 27, T_FULL = 33;    // ২৭-এ জানালা খোলা শুরু, ৩৩-এ পুরো
const float FAN_ON = 34, FAN_OFF = 32;   // পাখা: ৩৪-এ চালু, ৩২-এ বন্ধ
const float T_ALARM = 36;                // এর বেশি: সতর্কতা
const float T_COLD = 18;                 // রাতে এর কম হলে জানালা বন্ধ
const float H_DAMP = 90;                 // এর বেশি আর্দ্রতায় অন্তত একটু খোলা
const int DAMP_VENT = 20;                // সেই "একটু": ২০%
const int DEADBAND = 5;                  // ৫%-এর কম বদল হলে জানালা নড়বে না
const int SOIL_DRY = 30;                 // মাটি এর কম % হলে "পানি দাও"
const unsigned long HAND_MS = 1800000;   // হাতের আদেশ ৩০ মিনিট (অধ্যায় ৪৭)
const int VENT_CLOSED = 10, VENT_OPEN = 100;   // সার্ভোর কোণ

// ---- পিন ----
const int DHT_PIN = 4, LDR_PIN = 34, SOIL_PIN = 32, SOIL_PWR = 14, SERVO_PIN = 13;
const int RELAY_PIN = 23, LED_R = 25, LED_G = 26, LED_Y = 27, BUZZER_PIN = 16;
const int BUTTON_PIN = 17;

enum Mode { MD_AUTO, MD_HAND_OPEN, MD_STORM };
enum Why { W_NORMAL, W_DAMP, W_COLD, W_FAULT, W_MANUAL };   // জানালা কেন এমন
Mode mode = MD_AUTO;
Why why = W_NORMAL;
float tempC = NAN, hum = NAN, tMin = 99, tMax = -99;
int light = 0, soil = 0, ventPct = 0, ventTarget = 0, servoDeg = VENT_CLOSED;
bool fanOn = false;
unsigned long lastGood = 0, modeAt = 0;

DHT dht(DHT_PIN, DHT11);
Servo vent;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ---- অন্য ট্যাবের ফাংশন ----
void decide(); void moveVent(); void displayBegin(); void drawScreen();
void signals();

void readSensors() {
  float t = dht.readTemperature(), h = dht.readHumidity();
  if (!isnan(t) && !isnan(h) && t > 0 && t < 60) {
    tempC = t; hum = h; lastGood = millis();
    tMin = min(tMin, t); tMax = max(tMax, t);
  }
  light = 100 - analogRead(LDR_PIN) * 100 / 4095;     // অধ্যায় ১৫
  digitalWrite(SOIL_PWR, HIGH); delay(20);            // শুধু মাপার সময় (অধ্যায় ১৭)
  soil = map(analogRead(SOIL_PIN), 3200, 1200, 0, 100);   // শুকনো → ভেজা: মেপে বসাও
  soil = constrain(soil, 0, 100);
  digitalWrite(SOIL_PWR, LOW);
}

char readPress() {                           // ছাড়ার মুহূর্তে: ছোট S, লম্বা L
  static bool down = false;
  static unsigned long tDown = 0, tEdge = 0;
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  if (pressed != down && millis() - tEdge > 30) {
    tEdge = millis(); down = pressed;
    if (down) { tDown = millis(); return 0; }
    return (millis() - tDown < 600) ? 'S' : 'L';
  }
  return 0;
}

void setup() {
  Serial.begin(115200);
  int outs[] = {RELAY_PIN, LED_R, LED_G, LED_Y, BUZZER_PIN, SOIL_PWR};
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  dht.begin();
  vent.setPeriodHertz(50);
  vent.attach(SERVO_PIN, 500, 2400);
  vent.write(servoDeg);
  displayBegin();
  Serial.println("minute,temp_c,rh_pct,light,soil,vent_pct,fan,why");
}

void loop() {
  unsigned long now = millis();
  char p = readPress();                      // ছোট: হাতে খোলা ↔ নিজে · লম্বা: ঝড়
  if (p == 'S') { mode = (mode == MD_AUTO) ? MD_HAND_OPEN : MD_AUTO; modeAt = now; }
  if (p == 'L') { mode = MD_STORM; modeAt = now; }
  if (mode != MD_AUTO && now - modeAt > HAND_MS) mode = MD_AUTO;  // ৩০ মিনিট পর

  static unsigned long tRead = 0, tLog = 0;
  if (now - tRead >= 2000) { tRead = now; readSensors(); decide(); }
  moveVent();                                // ধীরে ধীরে লক্ষ্যের দিকে
  signals();
  static unsigned long tDraw = 0;
  if (now - tDraw >= 500) { tDraw = now; drawScreen(); }
  if (now - tLog >= 60000) {                 // প্রতি মিনিটে এক সারি: পরে চিত্র আঁকতে
    tLog = now;
    Serial.printf("%lu,%.1f,%.0f,%d,%d,%d,%d,%d\n", now / 60000, tempC, hum, light,
                  soil, ventPct, fanOn, why);
  }
}
