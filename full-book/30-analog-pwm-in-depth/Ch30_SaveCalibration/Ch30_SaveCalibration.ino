// অধ্যায় ৩০ – দুই-বিন্দু ক্যালিব্রেশন, যা বিদ্যুৎ চলে গেলেও মনে থাকে (Preferences)
// সংযোগ: LDR AO → GPIO 34 · বোতাম 17 ↔ GND · লাল LED 25 → ২২০ Ω → GND · Serial 115200
// ব্যবহার: LDR ঢেকে বোতাম চাপো (অন্ধকার বিন্দু), তারপর টর্চ ধরে আবার চাপো (উজ্জ্বল বিন্দু)
#include <Preferences.h>
const int SENSOR_PIN = 34, BUTTON_PIN = 17, LED_PIN = 25;
Preferences prefs;
int dark = 3000, bright = 500;        // প্রথমবারের আনুমানিক মান
int step = 0;                         // ০ = পরের চাপে অন্ধকার, ১ = পরের চাপে উজ্জ্বল

int readAvg() {                       // ৩২ বার পড়ে গড়
  long s = 0;
  for (int i = 0; i < 32; i++) { s += analogRead(SENSOR_PIN); delay(2); }
  return s / 32;
}

bool pressed() {                      // সহজ ডিবাউন্স: চাপ, তারপর ছাড়ার অপেক্ষা
  if (digitalRead(BUTTON_PIN) == HIGH) return false;
  delay(30);
  if (digitalRead(BUTTON_PIN) == HIGH) return false;
  while (digitalRead(BUTTON_PIN) == LOW) delay(5);
  return true;
}

void blink(int n) {
  for (int i = 0; i < 2 * n; i++) { digitalWrite(LED_PIN, i % 2 == 0); delay(120); }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  prefs.begin("ldrcal", false);       // নাম ≤ ১৫ অক্ষর
  dark = prefs.getInt("dark", dark);  // সংরক্ষিত না থাকলে আগের মানই থাকে
  bright = prefs.getInt("bright", bright);
  Serial.printf("সংরক্ষিত ক্যালিব্রেশন: অন্ধকার = %d, উজ্জ্বল = %d\n", dark, bright);
}

void loop() {
  if (pressed()) {
    int v = readAvg();
    if (step == 0) { dark = v; step = 1; blink(1);
                     Serial.printf("অন্ধকার বিন্দু = %d। এবার আলো ধরে চাপো।\n", v); }
    else {
      bright = v; step = 0; blink(2);
      if (abs(bright - dark) < 200) Serial.println("সতর্কতা: দুই বিন্দু খুব কাছে, আবার চেষ্টা করো।");
      else { prefs.putInt("dark", dark); prefs.putInt("bright", bright);
             Serial.printf("উজ্জ্বল বিন্দু = %d। সংরক্ষিত!\n", v); }
    }
  }
  int raw = readAvg();
  float pct = (bright == dark) ? 0 : (raw - dark) * 100.0 / (bright - dark);
  pct = constrain(pct, 0, 100);
  Serial.printf("কাঁচা %4d · আলো %5.1f %%%s\n", raw, pct, raw >= 4090 ? " (সীমায়!)" : "");
  delay(300);
}
