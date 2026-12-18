// অধ্যায় ২১ – IR সেন্সর কত দূরে "বাধা" বলে? HC-SR04 দিয়ে মেপে দেখো
// সংযোগ: IR OUT → GPIO 36 (VCC → 3V3)
//        HC-SR04: TRIG → GPIO 18, ECHO → ১ kΩ/২ kΩ বিভাজক → GPIO 19, VCC → VIN (অধ্যায় ১৯)
const int IR_PIN = 36;
const int TRIG_PIN = 18, ECHO_PIN = 19;

int lastState = HIGH;

int readIrStable() {
  while (true) {
    int a = digitalRead(IR_PIN);
    delay(2);
    if (a == digitalRead(IR_PIN)) return a;
  }
}

float distanceCm() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return us ? us * 0.0343 / 2.0 : -1;
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println("বস্তুটি দূর থেকে ধীরে ধীরে কাছে আনো");
}

void loop() {
  int state = readIrStable();
  if (lastState == HIGH && state == LOW) {             // ঠিক যে মুহূর্তে IR বাধা দেখল
    float d = distanceCm();
    if (d > 0) Serial.printf("IR সাড়া দিল %.1f সেমিতে\n", d);
    else       Serial.println("IR সাড়া দিল, কিন্তু HC-SR04 মাপতে পারেনি");
  }
  lastState = state;
  delay(70);                                           // HC-SR04: ৬০ ms-এর বেশি বিরতি
}
