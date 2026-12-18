// প্রকল্প P3 (অধ্যায় ৩৮) – পাম্প পরীক্ষা: চেপে ধরলে চলে, ছাড়লে থামে; প্রবাহ মাপা
// সংযোগ: রিলে (জাম্পার H) DC+ → VIN, DC− → GND, IN → GPIO 23 · বোতাম 17 ↔ GND
//        ভার: VIN → COM, NO → পাম্প (+), পাম্প (−) → GND · OLED SDA 21, SCL 22
// পাম্প না থাকলে NO → ২২০ Ω → LED → GND দিয়ে একই পরীক্ষা ("ডেমো পাম্প")
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
#include "oled_art.h"

const int RELAY_PIN = 23, BUTTON_PIN = 17;
const bool RELAY_ACTIVE_HIGH = true;     // কিটের মডিউল, জাম্পার H (অধ্যায় ২৫)
const unsigned long MAX_RUN_MS = 10000;  // একবারে সর্বোচ্চ ১০ s, চেপে থাকলেও

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Preferences prefs;
bool pumpOn = false;
unsigned long tStart = 0, lastRunMs = 0;
float flowMlPerS = 0;                             // মাপা প্রবাহ, মিলি/সেকেন্ড

void pumpSet(bool on) {
  digitalWrite(RELAY_PIN, on == RELAY_ACTIVE_HIGH ? HIGH : LOW);
  pumpOn = on;
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  pumpSet(false);                                 // প্রথম কাজ: পাম্প বন্ধ নিশ্চিত
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  Wire.begin(21, 22);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  prefs.begin("p3", false);
  flowMlPerS = prefs.getFloat("flow", 0);
  Serial.println("বোতাম চেপে ধরো: পাম্প চলবে। ছেড়ে দিলে থামবে।");
  Serial.println("কাপের পানি মেপে মিলিলিটার লিখে Enter দাও: প্রবাহ হিসাব হবে।");
}

void loop() {
  static bool mustRelease = false;               // ১০ s পর আবার চালাতে আগে ছাড়তে হবে
  bool held = digitalRead(BUTTON_PIN) == LOW;
  if (!held && millis() - tStart > 300) mustRelease = false;
  if (held && !pumpOn && !mustRelease) { pumpSet(true); tStart = millis(); }
  if (pumpOn && (!held || millis() - tStart >= MAX_RUN_MS)) {   // ছাড়লে, বা ১০ s হলে
    pumpSet(false);
    lastRunMs = millis() - tStart;
    tStart = millis();
    mustRelease = true;
    Serial.printf("পাম্প চলল %.1f সেকেন্ড\n", lastRunMs / 1000.0);
  }

  if (Serial.available() && !pumpOn) {           // মাপা পানি, যেমন 75
    int ml = Serial.parseInt();
    while (Serial.available()) Serial.read();
    if (ml > 0 && lastRunMs > 500) {
      flowMlPerS = ml * 1000.0 / lastRunMs;
      prefs.putFloat("flow", flowMlPerS);         // P03_AutoWater এখান থেকে পড়বে
      Serial.printf("প্রবাহ = %d ÷ %.1f = %.1f মিলি/সেকেন্ড\n",
                    ml, lastRunMs / 1000.0, flowMlPerS);
    }
  }

  oled.clearDisplay();
  oled.drawBitmap(0, 1, ICON_DROP, 16, 16, SSD1306_WHITE);
  oled.drawBitmap(20, 0, W_PUMP, W_PUMP_W, 18, SSD1306_WHITE);
  oled.setTextSize(2);
  oled.setCursor(70, 2);
  oled.print(pumpOn ? "ON" : "OFF");
  oled.setCursor(0, 26);
  float shown = pumpOn ? (millis() - tStart) / 1000.0 : lastRunMs / 1000.0;
  oled.printf("%.1f s", shown);                   // চলার সময়
  oled.setTextSize(1);
  oled.setCursor(0, 52);
  oled.printf("flow %.1f ml/s", flowMlPerS);
  oled.display();
}
