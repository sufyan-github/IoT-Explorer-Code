// প্রকল্প P15 (অধ্যায় ৫১) – উচ্চতা-পরীক্ষা: সেন্সর থেকে পানির উপরিতল, তাপ-সংশোধনসহ
// সংযোগ: HC-SR04 TRIG → 18, ECHO → ১ kΩ → 19 → ২ kΩ → GND · DHT11 → 4
// Serial 115200: "h120" লিখলে সেন্সরের উচ্চতা ১২০ সেমি (শূন্য-দাগ থেকে) সংরক্ষিত
#include <DHT.h>
#include <Preferences.h>

const int TRIG_PIN = 18, ECHO_PIN = 19;
DHT dht(4, DHT11);
Preferences prefs;
float mountCm = 100;                  // সেন্সর থেকে শূন্য-দাগ পর্যন্ত (মেপে বসাও)

float soundSpeed(float tC) {          // মিটার/সেকেন্ড: বাতাস গরম হলে শব্দ দ্রুত
  if (isnan(tC)) tC = 25;             // তাপ না পেলে ২৫ °C ধরো
  return 331.3 + 0.606 * tC;
}

unsigned long echoUs() {              // অধ্যায় ১৯
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  return pulseIn(ECHO_PIN, HIGH, 30000);
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  dht.begin();
  prefs.begin("p15", false);
  mountCm = prefs.getFloat("mount", 100);
  Serial.printf("সেন্সরের উচ্চতা %.1f সেমি · h<সংখ্যা> দিয়ে বদলাও\n", mountCm);
}

void loop() {
  if (Serial.available() && Serial.peek() == 'h') {
    Serial.read();
    float m = Serial.parseFloat();
    if (m > 20 && m < 500) { mountCm = m; prefs.putFloat("mount", m); }
    while (Serial.available()) Serial.read();
    Serial.printf("সংরক্ষিত: %.1f সেমি\n", mountCm);
  }
  float tC = dht.readTemperature();
  unsigned long us = echoUs();
  if (us == 0) { Serial.println("প্রতিধ্বনি নেই"); delay(1000); return; }
  float d343 = us * 0.0343 / 2;                       // সবসময় ৩৪৩ m/s ধরে
  float dFix = us * soundSpeed(tC) / 20000.0;         // তাপ অনুযায়ী (÷২, সেমিতে)
  Serial.printf("তাপ %.0f °C · দূরত্ব %.1f (৩৪৩ ধরে) / %.1f (ঠিক করা)",
                tC, d343, dFix);
  Serial.printf(" · উচ্চতা %.1f সেমি\n", mountCm - dFix);
  delay(1000);
}
