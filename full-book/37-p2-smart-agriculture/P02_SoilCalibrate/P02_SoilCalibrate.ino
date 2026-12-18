// প্রকল্প P2 (অধ্যায় ৩৭) – মাটির সেন্সরের ক্যালিব্রেশন: বোতাম চেপে শুকনো আর ভেজা মান ESP32-এ রাখা
// সংযোগ: মাটির কন্ট্রোল বোর্ড VCC → GPIO 14, GND → GND, AO → GPIO 32
//        OLED SDA 21, SCL 22 · বোতাম 17 ↔ GND · oled_art.h একই ফোল্ডারে
// ব্যবহার: প্রোব শুকনো মাটিতে → ছোট চাপ (শুকনো মান রাখা হয়)
//          প্রোব পানি-ভরা মাটিতে → লম্বা চাপ (ভেজা মান রাখা হয়)
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
#include "oled_art.h"

const int SOIL_PIN = 32, SOIL_PWR = 14, BUTTON_PIN = 17;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Preferences prefs;
int dryRaw, wetRaw;  // ESP32-এর স্থায়ী মেমোরি থেকে আসে
unsigned long savedAt = 0;

int readSoilRaw() {  // শুধু মাপার সময় বিদ্যুৎ (অধ্যায় ১৭)
  digitalWrite(SOIL_PWR, HIGH);
  delay(50);
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogRead(SOIL_PIN);
  digitalWrite(SOIL_PWR, LOW);
  return s / 16;
}

enum Gesture { NONE, CLICK, LONG_PRESS };
Gesture readButton() {                            // অধ্যায় ৩৩-এর এক বোতামের ইশারা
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
  pinMode(SOIL_PWR, OUTPUT);
  digitalWrite(SOIL_PWR, LOW);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Wire.begin(21, 22);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  prefs.begin("p2soil", false);  // P2-এর মূল প্রোগ্রামও এই নাম থেকে পড়ে
  dryRaw = prefs.getInt("dry", 3900);  // আগে রাখা না থাকলে অধ্যায় ১৭-এর মান
  wetRaw = prefs.getInt("wet", 1500);
  Serial.printf("এখন রাখা আছে: শুকনো=%d, ভেজা=%d\n", dryRaw, wetRaw);
}

void loop() {
  static unsigned long tRead = 0;
  static int raw = 0;
  if (millis() - tRead >= 1000) {
    tRead = millis(); raw = readSoilRaw(); Serial.printf("raw=%d\n", raw); }
  Gesture g = readButton();
  if (g == CLICK)      { dryRaw = raw; prefs.putInt("dry", dryRaw); savedAt = millis(); }
  if (g == LONG_PRESS) { wetRaw = raw; prefs.putInt("wet", wetRaw); savedAt = millis(); }
  if (g != NONE) {
    Serial.printf("রাখা হলো: শুকনো=%d, ভেজা=%d\n", dryRaw, wetRaw);
    if (dryRaw - wetRaw < 500) Serial.println("সাবধান: দুই মান খুব কাছে। প্রোব আর মাটি দেখো।");
  }

  oled.clearDisplay();
  if (millis() - savedAt < 1500 && savedAt > 0)  // দেড় সেকেন্ড "সংরক্ষিত" (অধ্যায় ৩৩)
    oled.drawBitmap(0, 0, W_SAVED, W_SAVED_W, 18, SSD1306_WHITE);
  else {
    oled.drawBitmap(0, 1, ICON_DROP, 16, 16, SSD1306_WHITE);
    oled.drawBitmap(20, 0, W_SOIL, W_SOIL_W, 18, SSD1306_WHITE);
  }
  oled.setTextSize(2);
  oled.setCursor(76, 2);
  oled.print(raw);                                // ডানে ওপরে: এখনকার কাঁচা মান
  oled.drawBitmap(0, 23, W_DRYV, W_DRYV_W, 18, SSD1306_WHITE);
  oled.setCursor(76, 25);
  oled.print(dryRaw);                             // সারি ২: রাখা শুকনো মান
  oled.drawBitmap(0, 45, W_WETV, W_WETV_W, 18, SSD1306_WHITE);
  oled.setCursor(76, 47);
  oled.print(wetRaw);                             // সারি ৩: রাখা ভেজা মান
  oled.display();
}
