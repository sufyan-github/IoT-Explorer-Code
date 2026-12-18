// প্রকল্প P10 (অধ্যায় ৪৫) – চালনা-পরীক্ষা: চাকা, সোজা চলা, ৪৫° ঘোরা, দুই সেন্সর
// সংযোগ: ENA 32, IN1 33, IN2 25 (বাঁ) · IN3 26, IN4 27, ENB 13 (ডান), EN জাম্পার খোলা
//        HC-SR04 TRIG 18, ECHO → ১ kΩ → 19 → ২ kΩ → GND · IR OUT 36 · বোতাম 17 ↔ GND
// Serial 115200: l r f b q e o · + − (সোজা চলা) · [ ] (ঘোরার সময়) · s (সংরক্ষণ)
#include <Preferences.h>

const int ENA = 32, IN1 = 33, IN2 = 25, IN3 = 26, IN4 = 27, ENB = 13;
const int TRIG_PIN = 18, ECHO_PIN = 19, IR_PIN = 36, BUTTON_PIN = 17;
const int SPEED = 170, TURN_SPEED = 160;
Preferences prefs;
int trim = 0;               // শতাংশ: + হলে বাঁ চাকা জোরে, ডান চাকা ধীরে
int lookMs = 250;           // এতক্ষণ ঘুরলে প্রায় ৪৫°

void motor(int pinA, int pinB, int en, int s) {   // −255…+255 (অধ্যায় ২৬)
  s = constrain(s, -255, 255);
  digitalWrite(pinA, s > 0 ? HIGH : LOW);
  digitalWrite(pinB, s < 0 ? HIGH : LOW);
  analogWrite(en, abs(s));
}

void drive(int l, int r) {                         // ট্রিম দিয়ে দুই চাকা মেলানো
  motor(IN1, IN2, ENA, l * (100 + trim) / 100);
  motor(IN3, IN4, ENB, r * (100 - trim) / 100);
}

void run(int l, int r, unsigned long ms) { drive(l, r); delay(ms); drive(0, 0); }

float readCm() {                                   // অধ্যায় ১৯
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return (us == 0) ? -1 : us * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);
  int outs[] = {IN1, IN2, IN3, IN4, TRIG_PIN};
  for (int p : outs) pinMode(p, OUTPUT);
  pinMode(ECHO_PIN, INPUT); pinMode(IR_PIN, INPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  drive(0, 0);
  prefs.begin("p10", false);
  trim = prefs.getInt("trim", 0);
  lookMs = prefs.getInt("look", 250);
  Serial.println("l বাঁ চাকা · r ডান চাকা · f সামনে · b পেছনে · q/e ৪৫° বাঁয়ে/ডানে");
  Serial.println("o আট বার ৪৫° · + − সোজা চলা · [ ] ঘোরার সময় · s সংরক্ষণ");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case 'l': run(SPEED, 0, 1000);                     break;
      case 'r': run(0, SPEED, 1000);                     break;
      case 'f': run(SPEED, SPEED, 2000);                 break;
      case 'b': run(-SPEED, -SPEED, 1000);               break;
      case 'q': run(-TURN_SPEED, TURN_SPEED, lookMs);    break;
      case 'e': run(TURN_SPEED, -TURN_SPEED, lookMs);    break;
      case 'o':                                          // ৮ × ৪৫° = এক পাক
        for (int i = 0; i < 8; i++) {
          run(TURN_SPEED, -TURN_SPEED, lookMs); delay(300);
        }
        break;
      case '+': trim = min(trim + 1, 15);   break;
      case '-': trim = max(trim - 1, -15);  break;
      case ']': lookMs += 10;               break;
      case '[': lookMs = max(lookMs - 10, 50); break;
      case 's': prefs.putInt("trim", trim); prefs.putInt("look", lookMs);
                Serial.println("সংরক্ষিত");  break;
      default:  return;                       // Enter-এর মতো অক্ষর বাদ
    }
    Serial.printf("ট্রিম %d%% · ৪৫° = %d ms\n", trim, lookMs);
  }
  if (digitalRead(BUTTON_PIN) == LOW) {    // বোতাম: ২ s পরে ২ s সোজা (মেঝেতে)
    delay(2000); run(SPEED, SPEED, 2000);
  }
  static unsigned long tPrint = 0;
  if (millis() - tPrint >= 300) {
    tPrint = millis();
    bool ir = digitalRead(IR_PIN) == LOW;  // LOW = কাছে বাধা (অধ্যায় ২১)
    Serial.printf("সামনে %.1f সেমি · IR %s\n", readCm(), ir ? "বাধা" : "-");
  }
}
