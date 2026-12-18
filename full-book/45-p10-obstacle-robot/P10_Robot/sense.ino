// P10 – sense.ino: সামনের HC-SR04 (দূরে), IR (খুব কাছে), বোতাম

float readCm() {                           // অধ্যায় ১৯; উত্তর নেই = ৪০০ (দূরে)
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 25000);
  return (us == 0) ? 400 : us * 0.0343 / 2.0;
}

float measureCm() {                        // থেমে তিনবার মেপে মাঝেরটি
  delay(80);                               // রোবটের দুলুনি থামুক
  float a = readCm(); delay(60);
  float b = readCm(); delay(60);
  float c = readCm();
  return max(min(a, b), min(max(a, b), c));   // মধ্যমা
}

void readSensors() {
  static unsigned long tSonar = 0;
  static int hits = 0;
  int a = digitalRead(IR_PIN);             // ৩৬: দুবার পড়ে মিলিয়ে (অধ্যায় ৮)
  delayMicroseconds(200);
  if (a == digitalRead(IR_PIN)) irNear = (a == LOW);
  if (millis() - tSonar >= 60) {           // ডেটাশিট: দুই মাপের মাঝে ৬০ ms
    tSonar = millis();
    frontCm = readCm();
    hits = (frontCm < STOP_CM) ? hits + 1 : 0;
    frontNear = hits >= 2;                 // পরপর দুবার কাছে = সত্যিই বাধা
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
