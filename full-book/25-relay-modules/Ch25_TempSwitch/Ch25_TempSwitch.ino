// অধ্যায় ২৫ – গরম হলে "পাখা" চালু: DHT11 + রিলে, দুই সীমা আর ন্যূনতম বিরতি
// সংযোগ: DHT11 DATA → GPIO 4 (অধ্যায় ১৪) · রিলে IN → GPIO 23, DC+ → VIN, DC− → GND
//        ভার: কম ভোল্টেজের ৫ V USB পাখা, বা অনুশীলনে LED (Ch25_RelayClick-এর মতো)
#include <DHT.h>

const int RELAY_PIN = 23;
const bool ACTIVE_HIGH = true;
const float ON_AT  = 30.0;          // এর সমান বা বেশি হলে চালু
const float OFF_AT = 28.0;          // এর সমান বা কম হলে বন্ধ
const unsigned long MIN_GAP_MS = 10000;  // দুই ক্লিকের মাঝে অন্তত ১০ সেকেন্ড

DHT dht(4, DHT11);
bool fanOn = false;
unsigned long lastSwitch = 0, lastRead = 0;

void relaySet(bool on) {
  digitalWrite(RELAY_PIN, (on == ACTIVE_HIGH) ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  relaySet(false);
  dht.begin();
}

void loop() {
  unsigned long now = millis();
  if (now - lastRead < 2000) return;        // DHT11: ২ সেকেন্ডে একবার
  lastRead = now;

  float t = dht.readTemperature();
  if (isnan(t)) { Serial.println("DHT11 পড়া যায়নি"); return; }

  bool want = fanOn ? (t > OFF_AT) : (t >= ON_AT);   // দুই সীমার নিয়ম
  if (want != fanOn && now - lastSwitch >= MIN_GAP_MS) {
    fanOn = want;
    relaySet(fanOn);
    lastSwitch = now;
    Serial.printf(">> পাখা %s\n", fanOn ? "চালু" : "বন্ধ");
  }
  Serial.printf("তাপমাত্রা %.1f °সে · পাখা %s\n", t, fanOn ? "চালু" : "বন্ধ");
}
