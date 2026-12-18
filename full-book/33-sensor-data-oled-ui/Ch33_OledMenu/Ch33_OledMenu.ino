// অধ্যায় ৩৩ – এক বোতামের মেনু: ক্লিকে পরের ঘর, লম্বা চাপে বাছাই; সেটিং Preferences-এ থাকে
// সংযোগ: OLED SDA 21, SCL 22 · DHT11 → GPIO 4 · বোতাম 17 ↔ GND · লাল LED 25 (২২০ Ω)
//        oled_art.h একই ফোল্ডারে থাকতে হবে
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <Preferences.h>
#include "oled_art.h"

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
DHT dht(4, DHT11);
Preferences prefs;
const int BUTTON_PIN = 17, ALARM_LED = 25;

enum Screen { HOME, MENU, EDIT };
Screen screen = HOME;
int item = 0;                                     // মেনুর কোন ঘর
const int N_ITEMS = 4;                            // সতর্কসীমা, একক, উজ্জ্বলতা, ফিরে যাও
int alarmC = 32;                                  // সেটিং ১: সতর্কতার তাপমাত্রা
bool useF = false;                                // সেটিং ২: °F দেখাব কি না
int bright = 2;                                   // সেটিং ৩: ০, ১, ২ (তিন ধাপ)
const uint8_t CONTRAST[3] = {10, 80, 255};
float tempC = NAN;
unsigned long tDht = 0, tDraw = 0, savedAt = 0;

enum Gesture { NONE, CLICK, LONG_PRESS };
Gesture readButton() {                            // অধ্যায় ২৯-এর ইশারা, সংক্ষেপে
  static bool down = false, longSent = false;
  static unsigned long tDown = 0, tEdge = 0;
  bool now = digitalRead(BUTTON_PIN) == LOW;
  if (now != down && millis() - tEdge > 30) {     // ডিবাউন্স
    tEdge = millis(); down = now;
    if (down) { tDown = millis(); longSent = false; }
    else if (!longSent) return CLICK;             // ছোট চাপ ছাড়া হলো
  }
  if (down && !longSent && millis()-tDown > 800) { longSent = true; return LONG_PRESS; }
  return NONE;
}

void applyBrightness() {
  oled.ssd1306_command(SSD1306_SETCONTRAST);
  oled.ssd1306_command(CONTRAST[bright]);
}

void saveSettings() {
  prefs.putInt("alarm", alarmC);
  prefs.putBool("useF", useF);
  prefs.putInt("bright", bright);
  savedAt = millis();
}

void drawMenuItem(int i, int y) {                 // একটি ঘর: বাংলা নাম + মান
  const uint8_t *w[] = {W_ALARM, W_UNIT, W_BRIGHT, W_BACK};
  const int ww[] = {W_ALARM_W, W_UNIT_W, W_BRIGHT_W, W_BACK_W};
  oled.drawBitmap(10, y, w[i], ww[i], 18, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(96, y + 6);
  if (i == 0) oled.printf("%dC", alarmC);
  if (i == 1) oled.print(useF ? "F" : "C");
  if (i == 2) oled.printf("%d/3", bright + 1);
}

void draw() {
  oled.clearDisplay();
  if (screen == HOME) {
    float shown = useF ? tempC * 9 / 5 + 32 : tempC;
    oled.drawBitmap(0, 1, ICON_THERMO, 16, 16, SSD1306_WHITE);
    if (savedAt > 0 && millis() - savedAt < 1500)   // সদ্য সংরক্ষণ হলে শিরোনামের জায়গায়
      oled.drawBitmap(22, 0, W_SAVED, W_SAVED_W, 18, SSD1306_WHITE);
    else oled.drawBitmap(22, 0, W_TEMP, W_TEMP_W, 18, SSD1306_WHITE);
    oled.setTextSize(3); oled.setCursor(0, 26);
    if (isnan(tempC)) oled.print("--"); else oled.print(shown, 1);
    oled.setTextSize(2); oled.print(useF ? "F" : "C");
    oled.setTextSize(1); oled.setCursor(0, 56);
    oled.print("long press: menu");
  } else {
    oled.drawBitmap(0, 0, W_MENU, W_MENU_W, 18, SSD1306_WHITE);
    for (int k = 0; k < 2; k++) {                 // একসঙ্গে দুটি ঘর দেখা যায় (স্ক্রল)
      int i = (item + k) % N_ITEMS;
      drawMenuItem(i, 22 + k * 21);
    }
    oled.fillTriangle(0, 26, 0, 36, 6, 31, SSD1306_WHITE);   // বাছাইয়ের তীর
    if (screen == EDIT) oled.drawRoundRect(90, 22, 38, 18, 4, SSD1306_WHITE);
  }
  oled.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(ALARM_LED, OUTPUT);
  Wire.begin(21, 22);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  dht.begin();
  prefs.begin("ch33menu", false);
  alarmC = prefs.getInt("alarm", 32);
  useF = prefs.getBool("useF", false);
  bright = prefs.getInt("bright", 2);
  applyBrightness();
}

void loop() {
  Gesture g = readButton();
  switch (screen) {                               // স্ক্রিনের স্টেট মেশিন
    case HOME:
      if (g == LONG_PRESS) { screen = MENU; item = 0; }
      break;
    case MENU:
      if (g == CLICK) item = (item + 1) % N_ITEMS;
      if (g == LONG_PRESS) {
        if (item == 3) { saveSettings(); screen = HOME; }   // ফিরে যাও = সংরক্ষণ
        else screen = EDIT;
      }
      break;
    case EDIT:
      if (g == CLICK) {                           // ক্লিকে মান বদলায়
        if (item == 0) alarmC = (alarmC >= 45) ? 20 : alarmC + 1;
        if (item == 1) useF = !useF;
        if (item == 2) { bright = (bright + 1) % 3; applyBrightness(); }
      }
      if (g == LONG_PRESS) screen = MENU;         // লম্বা চাপে মেনুতে ফেরা
      break;
  }
  if (millis() - tDht >= 2000) {
    tDht = millis();
    float t = dht.readTemperature();
    if (!isnan(t)) tempC = t;
  }
  digitalWrite(ALARM_LED, !isnan(tempC) && tempC >= alarmC);   // সতর্ক বাতি
  if (millis() - tDraw >= 100) { tDraw = millis(); draw(); }
}
