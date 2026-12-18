// অধ্যায় ১৪ – DHT11: তাপমাত্রা ও আর্দ্রতা মাপা
// সংযোগ (মডিউল): VCC → 3V3 (৫ V নয়!), GND → GND, DATA → GPIO 4
// লাইব্রেরি: "DHT sensor library" (Adafruit) + "Adafruit Unified Sensor"
// Serial Monitor: 115200 baud
#include <DHT.h>

const int DHT_PIN = 4;              // মাস্টার পিন-ম্যাপ
DHT dht(DHT_PIN, DHT11);            // সেন্সরের ধরন: DHT11

void setup() {
  Serial.begin(115200);
  dht.begin();
  delay(2000);                      // চালুর পর সেন্সরকে স্থির হতে দাও
  Serial.println("DHT11 মাপা শুরু (প্রতি ২ সেকেন্ডে)…");
}

void loop() {
  float h = dht.readHumidity();          // আপেক্ষিক আর্দ্রতা (%)
  float t = dht.readTemperature();       // তাপমাত্রা (°C)
  if (isnan(h) || isnan(t)) {            // পড়া ব্যর্থ হলে NaN আসে
    Serial.println("পড়া যায়নি! তার ও পিন মিলিয়ে দেখো।");
  } else {
    float hi = dht.computeHeatIndex(t, h, false);   // "অনুভূত তাপমাত্রা" (°C)
    Serial.printf("তাপমাত্রা: %.0f °C · আর্দ্রতা: %.0f %% · অনুভূত: %.1f °C\n", t, h, hi);
  }
  delay(2000);                           // DHT11: প্রতি সেকেন্ডে একবারের বেশি নয়
}
