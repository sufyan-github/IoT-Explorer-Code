// অধ্যায় ৫৫ · অনুশীলন A4 – ঘুমিয়ে খাতা: ৩০ s পরপর জেগে তাপ, ১০টি হলে সব ছাপো
// সংযোগ: DHT11 → 4 (ঘুমে RTC মেমোরি টিকে থাকে, সাধারণ মেমোরি মোছে; অধ্যায় ৪৮)
#include <DHT.h>
DHT dht(4, DHT11);
RTC_DATA_ATTR int n = 0;                     // ঘুমের পরও থাকে
RTC_DATA_ATTR float temps[10];

void setup() {
  Serial.begin(115200);
  dht.begin();
  delay(1500);                               // DHT11-কে জাগতে সময়
  float t = dht.readTemperature();
  temps[n++] = t;
  Serial.printf("জাগলাম %d নম্বর বার · %.1f °C\n", n, t);
  if (n == 10) {
    for (int i = 0; i < 10; i++) Serial.printf("%d: %.1f\n", i + 1, temps[i]);
    n = 0;
  }
  Serial.flush();
  esp_sleep_enable_timer_wakeup(30ULL * 1000000ULL);   // মাইক্রোসেকেন্ডে
  esp_deep_sleep_start();                    // এখান থেকে আর ফেরে না: আবার setup()
}

void loop() {}
