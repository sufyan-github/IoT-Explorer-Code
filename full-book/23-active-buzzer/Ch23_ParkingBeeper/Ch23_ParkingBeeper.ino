// অধ্যায় ২৩ – শব্দের পার্কিং সেন্সর: যত কাছে, তত দ্রুত বিপ
// সংযোগ: HC-SR04 অধ্যায় ১৯-এর মতো (TRIG 18, ECHO বিভাজক দিয়ে 19, VCC → VIN)
//        বাজার S → GPIO 16, "−" → GND · Serial Monitor: 115200 baud
const int TRIG_PIN = 18, ECHO_PIN = 19, BUZZER_PIN = 16;
const float NEAR_CM = 10;           // এর চেয়ে কাছে: একটানা শব্দ
const float FAR_CM  = 100;          // এর চেয়ে দূরে: চুপ
const unsigned long BEEP_MS = 50;   // প্রতিটি বিপের দৈর্ঘ্য

float dist = 999;                   // সর্বশেষ বিশ্বাসযোগ্য দূরত্ব (সেমি)
int misses = 0;                     // পরপর কতবার প্রতিধ্বনি পাইনি
unsigned long lastMeasure = 0, lastBeep = 0, lastPrint = 0;

float readOnce() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return (us == 0) ? 999 : us * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT); digitalWrite(BUZZER_PIN, LOW);
}

void loop() {
  unsigned long now = millis();

  if (now - lastMeasure >= 70) {    // প্রতি ৭০ ms-এ একবার মাপি
    lastMeasure = now;
    float d = readOnce();
    if (d < 999) { dist = d; misses = 0; }
    else if (++misses >= 3) dist = 999;      // টানা ৩ বার না পেলে তবেই "কিছু নেই"
  }

  if (dist <= NEAR_CM) {
    digitalWrite(BUZZER_PIN, HIGH);          // খুব কাছে: একটানা
  } else if (dist > FAR_CM) {
    digitalWrite(BUZZER_PIN, LOW);           // দূরে: চুপ
  } else {
    // ১০ সেমিতে প্রতি ১০০ ms-এ বিপ, ১০০ সেমিতে প্রতি ১০০০ ms-এ বিপ
    unsigned long period = 100 + (unsigned long)((dist - NEAR_CM) * 10);
    if (now - lastBeep >= period) lastBeep = now;
    digitalWrite(BUZZER_PIN, (now - lastBeep < BEEP_MS) ? HIGH : LOW);
  }

  if (now - lastPrint >= 300) {
    lastPrint = now;
    if (dist >= 999) Serial.println("সামনে কিছু নেই");
    else Serial.printf("দূরত্ব %.1f সেমি\n", dist);
  }
}
