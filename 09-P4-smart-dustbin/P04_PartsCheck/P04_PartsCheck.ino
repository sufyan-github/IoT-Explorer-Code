// প্রকল্প P4 (অধ্যায় ৩৯) – অংশ-পরীক্ষা; Serial-এ কোণ লিখে সার্ভো মাপা
// সংযোগ: HC-SR04 VCC → VIN, TRIG → 18, ECHO → ১ kΩ → 19 → ২ kΩ → GND
//        সার্ভো কমলা → 13, লাল → VIN, বাদামি → GND · IR OUT → 36, VCC → 3V3
//        LED: লাল 25, সবুজ 26, হলুদ 27 (প্রতিটি ২২০ Ω) · বাজার 16
#include <ESP32Servo.h>

const int TRIG_PIN = 18, ECHO_PIN = 19, SERVO_PIN = 13, IR_PIN = 36;
const int RED_LED = 25, GREEN_LED = 26, YELLOW_LED = 27, BUZZER_PIN = 16;
Servo lid;

float readCm() {                            // অধ্যায় ১৯
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return (us == 0) ? -1 : us * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT); pinMode(IR_PIN, INPUT);
  int leds[] = {RED_LED, GREEN_LED, YELLOW_LED};
  for (int pin : leds) {                    // তিন LED পালা করে একবার
    pinMode(pin, OUTPUT); digitalWrite(pin, HIGH); delay(300); digitalWrite(pin, LOW);
  }
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH); delay(80); digitalWrite(BUZZER_PIN, LOW);  // বিপ
  lid.setPeriodHertz(50);
  lid.attach(SERVO_PIN, 500, 2400);         // অধ্যায় ২৪-এর সীমা
  lid.write(90);
  Serial.println("Serial-এ ০–১৮০ কোণ লেখো: ঢাকনা বন্ধ আর খোলার কোণ খুঁজে নাও।");
}

void loop() {
  if (Serial.available()) {
    int deg = Serial.parseInt();
    while (Serial.available()) Serial.read();
    deg = constrain(deg, 0, 180);
    lid.write(deg);
    Serial.printf("সার্ভো %d°-এ\n", deg);
  }
  float d = readCm();
  bool irBlocked = digitalRead(IR_PIN) == LOW;   // বাধা = LOW (অধ্যায় ২১)
  Serial.printf("দূরত্ব %.1f সেমি · IR %s\n", d, irBlocked ? "বাধা" : "খোলা");
  digitalWrite(YELLOW_LED, irBlocked);
  delay(300);
}
