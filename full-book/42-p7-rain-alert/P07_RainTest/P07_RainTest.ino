// প্রকল্প P7 (অধ্যায় ৪২) – অংশ-পরীক্ষা: বৃষ্টি-বোর্ডের মান, ঢাকনার দুই কোণ
// সংযোগ: বৃষ্টি কন্ট্রোল বোর্ড VCC → GPIO 14, AO → 35, GND → GND
//        সার্ভো কমলা → 13, লাল → VIN, বাদামি → GND
// Serial-এ একটি কোণ (০–১৮০) লিখলে সার্ভো সেখানে যায়
#include <ESP32Servo.h>

const int RAIN_PIN = 35, RAIN_PWR = 14, SERVO_PIN = 13;
Servo cover;

int readRainRaw() {                          // শুধু মাপার ৫০ ms বিদ্যুৎ (অধ্যায় ১৬)
  digitalWrite(RAIN_PWR, HIGH);
  delay(50);
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogRead(RAIN_PIN);
  digitalWrite(RAIN_PWR, LOW);
  return s / 16;
}

void setup() {
  Serial.begin(115200);
  pinMode(RAIN_PWR, OUTPUT); digitalWrite(RAIN_PWR, LOW);
  cover.setPeriodHertz(50);
  cover.attach(SERVO_PIN, 500, 2400);
  cover.write(90);
  Serial.println("শুকনো বোর্ডের মান আর পুরো ভেজা বোর্ডের মান লিখে রাখো।");
}

void loop() {
  if (Serial.available()) {
    int deg = constrain(Serial.parseInt(), 0, 180);
    while (Serial.available()) Serial.read();
    cover.write(deg);
    Serial.printf("ঢাকনা %d°-এ\n", deg);
  }
  Serial.printf("বৃষ্টি-বোর্ড: %d (শুকনোয় বেশি, ভেজায় কম)\n", readRainRaw());
  delay(1000);
}
