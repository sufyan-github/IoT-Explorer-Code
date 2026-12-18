// অধ্যায় ১৯ – তাপমাত্রা অনুযায়ী শব্দের বেগ শুধরে দূরত্ব
// সংযোগ: HC-SR04 (TRIG 18, ECHO বিভাজক দিয়ে 19), DHT11 DATA → GPIO 4 (VCC → 3V3)
#include <DHT.h>
const int TRIG_PIN = 18, ECHO_PIN = 19;
DHT dht(4, DHT11);

unsigned long echoMicros() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  return pulseIn(ECHO_PIN, HIGH, 30000);
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  dht.begin();
  delay(2000);
}

void loop() {
  float t = dht.readTemperature();
  if (isnan(t)) t = 25;                           // DHT11 না পেলে ২৫ °C ধরি
  float speed = 331.3 + 0.606 * t;                // মিটার/সেকেন্ড (শুষ্ক বাতাসে আনুমানিক)
  unsigned long us = echoMicros();
  if (us == 0) { Serial.println("প্রতিধ্বনি পাইনি"); delay(1000); return; }
  float dFixed = us * 0.0343 / 2.0;               // সবসময় ৩৪৩ m/s ধরে
  float dTemp  = us * (speed / 10000.0) / 2.0;    // m/s → সেমি/µs: ÷ ১০,০০০
  Serial.printf("তাপমাত্রা %.0f °C, বেগ %.1f m/s | স্থির বেগে %.1f সেমি, শোধিত %.1f সেমি\n",
                t, speed, dFixed, dTemp);
  delay(2000);                                    // DHT11-এর জন্য ২ সেকেন্ড
}
