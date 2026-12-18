// প্রকল্প P9 (অধ্যায় ৪৪) – অংশ-পরীক্ষা: বাইরের IR, ভেতরের HC-SR04, গেটের কোণ, RGB
// সংযোগ: IR OUT → 36 (VCC → 3V3) · HC-SR04 TRIG → 18, ECHO → ১ kΩ → 19 → ২ kΩ → GND
//        সার্ভো → 13 (VIN) · RGB মডিউল 25/26/27 · Serial-এ কোণ লিখলে গেট সেখানে যায়
#include <ESP32Servo.h>

const int IR_PIN = 36, TRIG_PIN = 18, ECHO_PIN = 19, SERVO_PIN = 13;
const int R_PIN = 25, G_PIN = 26, B_PIN = 27;
Servo gate;

float readCm() {                             // অধ্যায় ১৯
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return (us == 0) ? -1 : us * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT); pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  gate.setPeriodHertz(50);
  gate.attach(SERVO_PIN, 500, 2400);
  gate.write(90);
  analogWrite(R_PIN, 0); analogWrite(G_PIN, 0); analogWrite(B_PIN, 0);
}

void loop() {
  if (Serial.available()) {
    int deg = constrain(Serial.parseInt(), 0, 180);
    while (Serial.available()) Serial.read();
    gate.write(deg);
    Serial.printf("গেট %d°-এ\n", deg);
  }
  bool outside = digitalRead(IR_PIN) == LOW;   // বাইরে গাড়ি = LOW (অধ্যায় ২১)
  float d = readCm();                          // ভেতরে: খালি পথে উল্টো দেয়াল পর্যন্ত দূরত্ব
  analogWrite(R_PIN, outside ? 255 : 0);       // বাইরে গাড়ি: লাল
  analogWrite(B_PIN, (d > 0 && d < 12) ? 255 : 0);  // ভেতরে: নীল
  Serial.printf("বাইরে %s · ভেতরে দূরত্ব %.1f সেমি\n", outside ? "গাড়ি" : "-", d);
  delay(300);
}
