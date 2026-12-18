// অধ্যায় ২৪ – হাত কাছে আনলে ঢাকনা খোলে (স্মার্ট ডাস্টবিনের প্রথম ধাপ)
// সংযোগ: HC-SR04 অধ্যায় ১৯-এর মতো (TRIG 18, ECHO বিভাজক দিয়ে 19, VCC → VIN)
//        সার্ভো: কমলা → GPIO 13, লাল → VIN, বাদামি → GND · Serial: 115200 baud
#include <ESP32Servo.h>

const int TRIG_PIN = 18, ECHO_PIN = 19, SERVO_PIN = 13;
const int CLOSED_DEG = 10;          // বন্ধ অবস্থার কোণ
const int OPEN_DEG = 100;           // খোলা অবস্থার কোণ
const float HAND_CM = 15;           // এর কাছে হাত এলে খুলবে
const unsigned long HOLD_MS = 3000; // হাত সরানোর পর কতক্ষণ খোলা থাকবে
const unsigned long STEP_MS = 10;   // প্রতি ১° ঘুরতে কত ms (ধীর = নিরাপদ)

Servo lid;
int pos = CLOSED_DEG;               // ঢাকনা এখন কত ডিগ্রিতে
unsigned long lastSeen = 0, lastStep = 0, lastMeasure = 0;

float readOnce() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long t = pulseIn(ECHO_PIN, HIGH, 30000);
  return (t == 0) ? 999 : t * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  lid.setPeriodHertz(50);
  lid.attach(SERVO_PIN, 500, 2400);
  lid.write(pos);
}

void loop() {
  unsigned long now = millis();

  if (now - lastMeasure >= 70) {    // প্রতি ৭০ ms-এ দূরত্ব মাপি
    lastMeasure = now;
    if (readOnce() < HAND_CM) {
      if (lastSeen == 0 || now - lastSeen > HOLD_MS) Serial.println("হাত! ঢাকনা খুলছে");
      lastSeen = now;
    }
  }

  bool wantOpen = (lastSeen != 0) && (now - lastSeen < HOLD_MS);
  int target = wantOpen ? OPEN_DEG : CLOSED_DEG;

  if (pos != target && now - lastStep >= STEP_MS) {   // ১° করে লক্ষ্যের দিকে
    lastStep = now;
    pos += (target > pos) ? 1 : -1;
    lid.write(pos);
    if (pos == CLOSED_DEG) Serial.println("ঢাকনা বন্ধ");
  }
}
