// অধ্যায় ৫৫ · পরীক্ষণ ৪ – শব্দের গতি: প্রতিধ্বনির সময় (১০টির গড়) আর বাতাসের তাপ
// সংযোগ: HC-SR04 TRIG 18, ECHO → ১ kΩ → 19 → ২ kΩ → GND · DHT11 → 4
#include <DHT.h>
DHT dht(4, DHT11);
const int TRIG = 18, ECHO = 19;

unsigned long echoUs() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10); digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH, 30000);
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  dht.begin();
  Serial.println("echo_us_avg,temp_C,c_theory_m_s");
}

void loop() {
  unsigned long sum = 0; int n = 0;
  for (int i = 0; i < 10; i++) {
    unsigned long us = echoUs();
    if (us) { sum += us; n++; }
    delay(60);
  }
  float t = dht.readTemperature();
  if (n) Serial.printf("%lu,%.1f,%.1f\n", sum / n, t, 331.3 + 0.606 * t);
  else Serial.println("প্রতিধ্বনি নেই");
  delay(1000);
}
