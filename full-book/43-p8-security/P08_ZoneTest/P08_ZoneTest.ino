// প্রকল্প P8 (অধ্যায় ৪৩) – অংশ-পরীক্ষা: দরজার IR, ঘরের PIR, বোতামের ছোট-লম্বা চাপ
// সংযোগ: IR OUT → 36 (VCC → 3V3) · PIR OUT → 39 (VCC → VIN) · বোতাম 17 ↔ GND
//        LED: লাল 25, সবুজ 26, হলুদ 27 (২২০ Ω) · বাজার 16
const int IR_PIN = 36, PIR_PIN = 39, BUTTON_PIN = 17, BUZZER_PIN = 16;
const int RED_LED = 25, GREEN_LED = 26, YELLOW_LED = 27;

bool stableRead(int pin) {  // ৩৬, ৩৯: দুবার পড়ে মিললে তবে মানি (অধ্যায় ৮)
  int a = digitalRead(pin);
  delayMicroseconds(200);
  return a == digitalRead(pin) ? a : stableRead(pin);
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT); pinMode(PIR_PIN, INPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  int leds[] = {RED_LED, GREEN_LED, YELLOW_LED};
  for (int p : leds) {                     // তিন LED পালা করে
    pinMode(p, OUTPUT); digitalWrite(p, HIGH); delay(300); digitalWrite(p, LOW);
  }
  Serial.println("PIR স্থির হচ্ছে (১ মিনিট)। বোতামে ছোট আর লম্বা চাপ দিয়ে দেখো।");
}

void loop() {
  static bool down = false;
  static unsigned long tDown = 0;
  bool door = stableRead(IR_PIN) == LOW;   // বাধা = LOW (অধ্যায় ২১)
  bool room = stableRead(PIR_PIN) == HIGH; // গতি = HIGH (অধ্যায় ২০)
  digitalWrite(YELLOW_LED, door);
  digitalWrite(RED_LED, room);

  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  if (pressed && !down) { down = true; tDown = millis(); }
  if (!pressed && down && millis() - tDown > 30) {  // ছাড়ার মুহূর্তে চাপের দৈর্ঘ্য
    down = false;
    unsigned long len = millis() - tDown;
    const char *kind = len < 600 ? "ছোট (S)"
                     : (len < 2000 ? "লম্বা (L)" : "চেপে ধরা (HOLD)");
    Serial.printf("চাপ %lu ms: %s\n", len, kind);
    digitalWrite(GREEN_LED, HIGH); digitalWrite(BUZZER_PIN, HIGH); delay(60);
    digitalWrite(GREEN_LED, LOW);  digitalWrite(BUZZER_PIN, LOW);
  }
  static unsigned long tPrint = 0;
  if (millis() - tPrint >= 1000) {
    tPrint = millis();
    Serial.printf("দরজা %s · ঘর %s\n", door ? "বাধা" : "-", room ? "গতি" : "-");
  }
}
