// অধ্যায় ৫৫ · অনুশীলন A6 – সার্ভো-রাডার: প্রতি ১০°-এ দূরত্ব, সবচেয়ে কাছের বস্তু
// সংযোগ: সার্ভো সংকেত → 13 (লাল VIN) · HC-SR04 TRIG 18, ECHO → ১ kΩ → 19 → ২ kΩ → GND
#include <ESP32Servo.h>
Servo head;
const int TRIG = 18, ECHO = 19;

float distanceCm() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10); digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 25000);   // ~৪ মিটার পর্যন্ত
  return us ? us * 0.0343 / 2 : -1;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  head.setPeriodHertz(50);
  head.attach(13, 500, 2400);                // অধ্যায় ২৪-এর মাপা সীমা বসাও
}

void loop() {
  int bestAngle = -1; float best = 1e9;
  for (int a = 0; a <= 180; a += 10) {
    head.write(a);
    delay(250);                               // সার্ভো পৌঁছাক, কাঁপুনি থামুক
    float d = distanceCm();
    Serial.printf("%3d° : %s\n", a, d < 0 ? "কিছু নেই" : String(d, 1).c_str());
    if (d > 0 && d < best) { best = d; bestAngle = a; }
  }
  if (bestAngle >= 0)
    Serial.printf("সবচেয়ে কাছে: %d°-এ %.1f সেমি\n\n", bestAngle, best);
  head.write(90);
  delay(3000);
}
