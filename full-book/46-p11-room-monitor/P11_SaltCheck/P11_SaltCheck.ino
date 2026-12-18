// প্রকল্প P11 (অধ্যায় ৪৬) – লবণ-পরীক্ষা: DHT11-এর আর্দ্রতা যাচাই আর সংশোধন
// সংযোগ: DHT11 → GPIO 4 · OLED SDA 21, SCL 22 · বোতাম 17 ↔ GND · Serial 115200
// ভেজা লবণের বন্ধ কৌটায় সেন্সর রাখো: ২–৩ ঘণ্টা পর বাতাস প্রায় ৭৫% (২৫ °C-এ ৭৫.৩%)
// বোতামে লম্বা চাপ (২ s) বা Serial-এ c: সংশোধন = ৭৫ − গড়, সংরক্ষণ · r: মুছে ফেলো
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>

const float SALT_RH = 75.0;          // খাবার লবণের সম্পৃক্ত দ্রবণের ওপরের বাতাস
const int N = 60;                    // শেষ ৬০টি মাপ = ৫ মিনিট (প্রতি ৫ s)
const int BUTTON_PIN = 17;
DHT dht(4, DHT11);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Preferences prefs;
float buf[N], tempC = NAN, lastH = NAN, offset = 0;
int count = 0, head = 0;

float average() {
  float s = 0;
  for (int i = 0; i < count; i++) s += buf[i];
  return s / count;
}
float spread() {                     // শেষ ৫ মিনিটে সবচেয়ে বেশি − সবচেয়ে কম
  float lo = 100, hi = 0;
  for (int i = 0; i < count; i++) { lo = min(lo, buf[i]); hi = max(hi, buf[i]); }
  return hi - lo;
}
bool stable() { return count == N && spread() <= 2; }

void saveOffset() {
  if (!stable()) { Serial.println("এখনো স্থির নয়: আরও অপেক্ষা করো"); return; }
  float off = SALT_RH - average();
  if (fabs(off) > 15) {
    Serial.println("পার্থক্য ১৫%-এর বেশি: কৌটা বা সেন্সর দেখো"); return;
  }
  offset = off;
  prefs.putFloat("hoff", offset);
  Serial.printf("সংশোধন %+.1f%% সংরক্ষিত\n", offset);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  dht.begin();
  Wire.begin(21, 22);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  prefs.begin("p11", false);
  offset = prefs.getFloat("hoff", 0);
  Serial.println("মিনিট,তাপমাত্রা,আর্দ্রতা,৫ মিনিটের গড়");
}

void loop() {
  static unsigned long tRead = 0, tDown = 0;
  if (millis() - tRead >= 5000) {
    tRead = millis();
    float t = dht.readTemperature(), h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      tempC = t; lastH = h;
      buf[head] = h; head = (head + 1) % N; if (count < N) count++;
      Serial.printf("%.1f,%.0f,%.0f,%.1f\n", millis() / 60000.0, t, h, average());
    }
  }
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'c') saveOffset();
    if (c == 'r') {
      offset = 0; prefs.putFloat("hoff", 0); Serial.println("সংশোধন মুছে ফেলা হলো");
    }
  }
  bool down = digitalRead(BUTTON_PIN) == LOW;    // লম্বা চাপ: ২ s ধরে রাখো
  if (down && tDown == 0) tDown = millis();
  if (!down) tDown = 0;
  if (down && tDown && millis() - tDown > 2000) {
    saveOffset(); tDown = 0; delay(500);
  }

  static unsigned long tDraw = 0;
  if (millis() - tDraw >= 500) {
    tDraw = millis();
    oled.clearDisplay();
    oled.setTextSize(1); oled.setCursor(0, 0); oled.print("SALT TEST  target 75%");
    oled.setTextSize(2); oled.setCursor(0, 14);
    if (isnan(lastH)) oled.print("RH --");
    else oled.printf("RH %.0f%%", lastH);
    oled.setTextSize(1); oled.setCursor(0, 34);
    if (count) oled.printf("avg %.1f  spread %.0f", average(), spread());
    oled.setCursor(0, 44);
    oled.printf("T %.0fC  %s", tempC, stable() ? "STABLE" : "wait...");
    oled.setCursor(0, 56); oled.printf("saved offset %+.1f", offset);
    oled.display();
  }
}
