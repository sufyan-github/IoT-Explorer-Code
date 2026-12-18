// প্রকল্প P13 (অধ্যায় ৪৯) – সৌরশক্তির পরিবেশ-প্রহরী: মূল ফাইল (জাগো, মাপো, ঘুমাও)
// ট্যাব: power.ino (ব্যাটারি, প্যানেল, সূচি) · cloud.ino (Wi-Fi, ThingSpeak)
// সংযোগ: DHT11 → 4 · LDR AO → 34 · দুটির VCC ← GPIO 14 · বিভাজক: P13_PowerCheck
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <DHT.h>
#include "secrets.h"

// ---- ব্যাটারি অনুযায়ী পাঁচ ধাপ: কম শক্তিতে কম কাজ ----
struct Level { float minV; uint32_t sleepS; int sendEvery; const char *name; };
const Level LEVELS[] = {
  {3.90,   300, 6, "full"},    // ভরা: ৫ মিনিট পরপর মাপ, আধা ঘণ্টায় পাঠানো
  {3.70,   600, 6, "good"},    // ভালো: ১০ মিনিট, ঘণ্টায় পাঠানো
  {3.50,  1800, 4, "low"},     // কম: ৩০ মিনিট, ২ ঘণ্টায় পাঠানো
  {3.30,  3600, 0, "save"},    // বাঁচাও: ঘণ্টায় মাপ, Wi-Fi নয়
  {0.00, 21600, 0, "rest"},    // বিশ্রাম: ৬ ঘণ্টা ঘুম, মাপও নয়
};
const int N_LEVELS = 5;
const float UP_GAP = 0.05;     // ওপরের ধাপে উঠতে আরও ০.০৫ V লাগবে (ফেরার ফাঁক)

// ---- পিন ----
const int DHT_PIN = 4, LDR_PIN = 34, SENSOR_PWR = 14, BATT_PIN = 35, PANEL_PIN = 32;

// ---- RTC মেমোরি: ঘুমের পরও থাকে ----
RTC_DATA_ATTR int bootCount = 0, level = 1, wakes = 0, n = 0, sends = 0, fails = 0;
RTC_DATA_ATTR float sumT = 0, sumH = 0, sumL = 0, minBatt = 9;

DHT dht(DHT_PIN, DHT11);

// ---- অন্য ট্যাবের ফাংশন ----
float readBattery(); float readPanel(); int levelFor(float v, int last);
bool sendCloud(float t, float h, float light, float vb, float vp);

void sleepFor(uint32_t s, unsigned long t0) {
  Serial.printf("জেগে ছিলাম %lu ms · ঘুম %lu s\n", millis() - t0, (unsigned long)s);
  Serial.flush();
  esp_sleep_enable_timer_wakeup((uint64_t)s * 1000000ULL);
  esp_deep_sleep_start();
}

void setup() {
  unsigned long t0 = millis();
  Serial.begin(115200);
  bootCount++;
  float vb = readBattery(), vp = readPanel();
  minBatt = min(minBatt, vb);
  level = levelFor(vb, level);
  const Level &L = LEVELS[level];
  Serial.printf("\n#%d · ব্যাটারি %.2f V · প্যানেল %.2f V · ধাপ %s\n",
                bootCount, vb, vp, L.name);
  if (level == N_LEVELS - 1) sleepFor(L.sleepS, t0);   // বিশ্রাম: সোজা ঘুম

  pinMode(SENSOR_PWR, OUTPUT);
  digitalWrite(SENSOR_PWR, HIGH);             // শুধু মাপার সময় সেন্সরে বিদ্যুৎ
  dht.begin();
  delay(1100);                                // DHT11: চালুর পর ১ s-এর বেশি
  float t = dht.readTemperature(), h = dht.readHumidity();
  float light = 100.0 - analogRead(LDR_PIN) * 100.0 / 4095;   // অধ্যায় ১৫
  digitalWrite(SENSOR_PWR, LOW);
  if (!isnan(t) && !isnan(h)) { sumT += t; sumH += h; sumL += light; n++; }

  wakes++;
  if (L.sendEvery > 0 && wakes >= L.sendEvery && n > 0) {
    bool ok = sendCloud(sumT / n, sumH / n, sumL / n, vb, vp);
    Serial.printf("পাঠানো %s (%d সফল, %d ব্যর্থ)\n", ok ? "সফল" : "ব্যর্থ",
                  sends + ok, fails + !ok);
    if (ok) { sends++; sumT = sumH = sumL = 0; n = 0; minBatt = 9; }
    else fails++;                             // গড় চলতে থাকে, পরের বার আবার চেষ্টা
    wakes = 0;
  }
  sleepFor(L.sleepS, t0);
}

void loop() {}                                // কখনো আসে না
