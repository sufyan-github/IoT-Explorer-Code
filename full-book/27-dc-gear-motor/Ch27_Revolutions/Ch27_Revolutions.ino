// অধ্যায় ২৭ – ঠিক N পাক ঘুরে থামো (দূরত্ব মাপার প্রথম ধাপ)
// সংযোগ: Ch27_Tachometer-এর মতো · Serial-এ পাকের সংখ্যা লেখো (যেমন 5)
const int ENA = 32, IN1 = 33, IN2 = 25, IR_PIN = 36;
const int MARKS = 4;
const int FAST = 200, SLOW = 110;   // দূরে দ্রুত, লক্ষ্যের কাছে ধীরে
const float WHEEL_CM = 6.5;

int readIrStable() {
  while (true) {
    int a = digitalRead(IR_PIN);
    delay(2);
    if (a == digitalRead(IR_PIN)) return a;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(IR_PIN, INPUT);
  analogWrite(ENA, 0);
  Serial.println("কয় পাক ঘুরবে? সংখ্যা লিখে Enter চাপো।");
}

void loop() {
  if (!Serial.available()) return;
  int revs = Serial.readStringUntil('\n').toInt();
  if (revs <= 0) return;

  int target = revs * MARKS, n = 0, last = readIrStable();
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  unsigned long t0 = millis();
  while (n < target && millis() - t0 < 30000) {   // ৩০ s-এর বেশি নয় (আটকে গেলে নিরাপত্তা)
    analogWrite(ENA, (target - n > MARKS) ? FAST : SLOW);   // শেষ পাকে ধীরে
    int s = readIrStable();
    if (last == HIGH && s == LOW) n++;
    last = s;
  }
  digitalWrite(IN2, HIGH);                        // ব্রেক: IN1 = IN2 = HIGH
  analogWrite(ENA, 255);
  delay(300);
  analogWrite(ENA, 0);                            // তারপর বিদ্যুৎ বন্ধ

  float cm = (float)n / MARKS * 3.1416 * WHEEL_CM;
  Serial.printf("লক্ষ্য %d পাক · গোনা %d দাগ (%.2f পাক) · ৬.৫ সেমি চাকায় ≈ %.1f সেমি\n",
                revs, n, (float)n / MARKS, cm);
}
