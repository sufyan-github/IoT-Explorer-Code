// P9 – sensors.ino: বাইরের IR, ভেতরের HC-SR04 (পরপর দুবার), বোতামের চাপ

float readCm() {                           // অধ্যায় ১৯
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return (us == 0) ? -1 : us * 0.0343 / 2.0;
}

void readSensors() {
  static unsigned long tSonar = 0;
  static int hits = 0, misses = 0;
  int a = digitalRead(IR_PIN);             // ৩৬: দুবার পড়ে মিলিয়ে (অধ্যায় ৮)
  delayMicroseconds(200);
  if (a == digitalRead(IR_PIN)) outsideCar = (a == LOW);
  if (millis() - tSonar >= 60) {           // ডেটাশিট: দুই মাপের মাঝে ৬০ ms
    tSonar = millis();
    float d = readCm();
    bool near = d > 0 && d < INSIDE_CM;
    hits = near ? hits + 1 : 0;
    misses = near ? 0 : misses + 1;
    if (hits >= 2) insideCar = true;       // পরপর দুবার কাছে = গাড়ি
    if (misses >= 2) insideCar = false;    // পরপর দুবার দূরে = খালি
  }
}

char readPress() {                         // ছাড়ার মুহূর্তে: ছোট S, লম্বা L
  static bool down = false;
  static unsigned long tDown = 0, tEdge = 0;
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  if (pressed != down && millis() - tEdge > 30) {
    tEdge = millis(); down = pressed;
    if (down) { tDown = millis(); return 0; }
    return (millis() - tDown < 600) ? 'S' : 'L';
  }
  return 0;
}
