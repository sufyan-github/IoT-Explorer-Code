// অধ্যায় ৪৮ – ঘুমন্ত খাতা: জেগে মাপো, RTC মেমোরিতে রাখো, আবার ঘুমাও (ডিপ-স্লিপ)
// সংযোগ: DHT11 → GPIO 4 (অধ্যায় ১৪) · Serial Monitor 115200
// শক্তির বাজেটের হাতে-কলমে উদাহরণ: বেশির ভাগ সময় ঘুম, অল্প সময় কাজ
#include <DHT.h>

const uint64_t SLEEP_S = 60;          // প্রতি ৬০ s একবার জাগো
const int BATCH = 10;                 // ১০টি মাপ জমলে একসঙ্গে "পাঠাও"
RTC_DATA_ATTR int bootCount = 0;      // RTC মেমোরি: ডিপ-স্লিপেও মুছে যায় না
RTC_DATA_ATTR int16_t temps[BATCH];   // ×১০ করে রাখা তাপমাত্রা
RTC_DATA_ATTR int stored = 0;
DHT dht(4, DHT11);

void setup() {
  unsigned long t0 = millis();
  Serial.begin(115200);
  bootCount++;
  bool timer = esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_TIMER;
  Serial.printf("\n%s · জাগা #%d\n", timer ? "টাইমারে জেগেছি" : "প্রথমবার চালু",
                bootCount);

  dht.begin();
  delay(1100);                        // DHT11: চালুর পর অন্তত ১ s (ডেটাশিট)
  float t = dht.readTemperature();
  if (!isnan(t) && stored < BATCH) temps[stored++] = lround(t * 10);
  Serial.printf("%.1f °C · জমা %d/%d\n", t, stored, BATCH);

  if (stored >= BATCH) {              // আসল প্রকল্পে: এখানেই Wi-Fi চালু করে পাঠানো
    Serial.print("একসঙ্গে পাঠাও:");
    for (int i = 0; i < stored; i++) Serial.printf(" %.1f", temps[i] / 10.0);
    Serial.println();
    stored = 0;
  }

  Serial.printf("জেগে ছিলাম %lu ms; এখন %llu s ঘুম\n", millis() - t0, SLEEP_S);
  Serial.flush();                     // সব লেখা বেরিয়ে যাক, তারপর ঘুম
  esp_sleep_enable_timer_wakeup(SLEEP_S * 1000000ULL);
  esp_deep_sleep_start();             // এখানেই শেষ: জাগলে আবার setup() থেকে
}

void loop() {}                        // কখনো আসে না
