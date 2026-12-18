// অধ্যায় ২৭ – IR সেন্সর দিয়ে মোটরের গতি (RPM) মাপা; গতি দাও Serial থেকে
// সংযোগ: মোটর A অধ্যায় ২৬-এর মতো (ENA 32, IN1 33, IN2 25; ৬×AA ব্যাটারি; GND একসঙ্গে)
//        IR OUT → GPIO 36, VCC → 3V3 · দ্বিতীয় শ্যাফটে কাগজের চাকতি (৪টি সাদা দাগ)
const int ENA = 32, IN1 = 33, IN2 = 25, IR_PIN = 36;
const int MARKS = 4;                // চাকতিতে সাদা দাগের সংখ্যা

float avgPeriod = 0;                // দুই দাগের মাঝের গড় সময় (ms)
unsigned long lastMark = 0, lastPrint = 0;
int lastState = HIGH;

int readIrStable() {                // GPIO 36: দুবার পড়ে মিললে তবেই (অধ্যায় ২১)
  while (true) {
    int a = digitalRead(IR_PIN);
    delay(2);
    if (a == digitalRead(IR_PIN)) return a;
  }
}

void motorA(int duty) {             // শুধু সামনে; ০–২৫৫
  digitalWrite(IN1, duty > 0 ? HIGH : LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, constrain(duty, 0, 255));
}

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(IR_PIN, INPUT);
  motorA(0);
  Serial.println("০–২৫৫-এর মধ্যে ডিউটি লিখে Enter চাপো (যেমন 200)।");
}

void loop() {
  if (Serial.available()) {                       // নতুন গতি
    int d = Serial.readStringUntil('\n').toInt();
    motorA(d);
    Serial.printf(">> ডিউটি %d\n", d);
  }

  int state = readIrStable();
  if (lastState == HIGH && state == LOW) {        // সাদা দাগ সামনে এল
    unsigned long now = millis();
    if (lastMark != 0) {
      float p = now - lastMark;
      avgPeriod = (avgPeriod == 0) ? p : 0.7 * avgPeriod + 0.3 * p;   // মসৃণ গড়
    }
    lastMark = now;
  }
  lastState = state;

  if (millis() - lastMark > 2000) avgPeriod = 0;  // ২ সেকেন্ড দাগ নেই: থেমে আছে

  if (millis() - lastPrint >= 500) {
    lastPrint = millis();
    float rpm = (avgPeriod > 0) ? 60000.0 / (avgPeriod * MARKS) : 0;
    Serial.printf("গতি ≈ %.0f RPM\n", rpm);
  }
}
