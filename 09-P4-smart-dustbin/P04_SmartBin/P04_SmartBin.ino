// প্রকল্প P4 (অধ্যায় ৩৯) – স্মার্ট ডাস্টবিন: হাত দেখলে ঢাকনা খোলে, ভরে গেলে জানায়
// সংযোগ: P04_PartsCheck-এর মতো, সঙ্গে বোতাম 17 ↔ GND (রক্ষণাবেক্ষণ মোড)
#include <ESP32Servo.h>

// ---- সেটিং (P04_PartsCheck দিয়ে মেপে বসাও) ----
const int CLOSED_DEG = 10, OPEN_DEG = 100;    // ঢাকনার দুই কোণ
const float HAND_MIN = 3, HAND_MAX = 20;      // এই দূরত্বের মধ্যে হাত (সেমি)
const int NEED_HITS = 2;                      // পরপর কয়বার হাত দেখলে খুলবে
const unsigned long HOLD_MS = 3000;           // হাত সরানোর পর কতক্ষণ খোলা
const unsigned long STEP_MS = 8;              // প্রতি ১° কত ms (ধীর = নিরাপদ)
const unsigned long FULL_MS = 5000;           // IR টানা এতক্ষণ বাধা দেখলে "ভরা"

// ---- পিন (মাস্টার পিন-ম্যাপ) ----
const int TRIG_PIN = 18, ECHO_PIN = 19, SERVO_PIN = 13, IR_PIN = 36;
const int RED_LED = 25, GREEN_LED = 26, YELLOW_LED = 27;
const int BUZZER_PIN = 16, BUTTON_PIN = 17;

Servo lid;
int pos = CLOSED_DEG;                         // ঢাকনা এখন কোথায় (প্রোগ্রাম মনে রাখে)
int hits = 0, opens = 0;
bool binFull = false, service = false;
unsigned long lastHand = 0, lastMove = 0, irSince = 0, beepUntil = 0;

float readCm() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return (us == 0) ? -1 : us * 0.0343 / 2.0;
}

void beep(int ms) {                    // অপেক্ষা ছাড়া বিপ: কখন থামবে লিখে রাখা
  digitalWrite(BUZZER_PIN, HIGH);
  beepUntil = millis() + ms;
}

bool clicked() {                              // অধ্যায় ১৪-এর ডিবাউন্স, সংক্ষেপে
  static int last = HIGH;
  static unsigned long tEdge = 0;
  int now = digitalRead(BUTTON_PIN);
  if (now != last && millis() - tEdge > 40) {
    tEdge = millis(); last = now;
    return now == LOW;
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT); pinMode(IR_PIN, INPUT);
  pinMode(RED_LED, OUTPUT); pinMode(GREEN_LED, OUTPUT); pinMode(YELLOW_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  lid.setPeriodHertz(50);
  lid.attach(SERVO_PIN, 500, 2400);
  lid.write(pos);                             // শুরুতে বন্ধ
}

void loop() {
  unsigned long now = millis();
  static unsigned long tMeasure = 0;

  // ১. হাত খোঁজা: প্রতি ৭০ ms, পরপর দুবার দেখলে তবেই বিশ্বাস
  if (now - tMeasure >= 70) {
    tMeasure = now;
    float d = readCm();
    bool hand = d >= HAND_MIN && d <= HAND_MAX;
    hits = hand ? hits + 1 : 0;
    if (hits >= NEED_HITS) {
      if (lastHand == 0 || now - lastHand > HOLD_MS) {   // নতুন করে খোলা
        opens++;
        beep(binFull ? 400 : 60);             // ভরা থাকলে লম্বা বিপ: "খালি করো"
        Serial.printf("খোলা হলো: আজ %d বার%s\n", opens, binFull ? " (ভরা!)" : "");
      }
      lastHand = now;                         // বন্ধ হওয়ার পথেও: ঢাকনা আবার খোলে
    }
  }

  // ২. বোতাম: রক্ষণাবেক্ষণ মোড (খালি করার সময় ঢাকনা খোলা থাকে)
  if (clicked()) {
    service = !service;
    Serial.println(service ? "রক্ষণাবেক্ষণ: ঢাকনা খোলা থাকবে" : "স্বাভাবিক মোড");
    if (!service) { binFull = false; irSince = 0; }   // খালি করা হলো ধরে নিই
  }

  // ৩. ঢাকনা: লক্ষ্যের দিকে ১° করে
  bool wantOpen = service || (lastHand != 0 && now - lastHand < HOLD_MS);
  int target = wantOpen ? OPEN_DEG : CLOSED_DEG;
  if (pos != target && now - lastMove >= STEP_MS) {
    lastMove = now;
    pos += (target > pos) ? 1 : -1;
    lid.write(pos);
  }

  // ৪. ভরা কি না: ঢাকনা বন্ধ থাকা অবস্থায় IR টানা ৫ s বাধা দেখলে
  bool irBlocked = digitalRead(IR_PIN) == LOW;
  if (pos == CLOSED_DEG && irBlocked) {
    if (irSince == 0) irSince = now;
    if (!binFull && now - irSince >= FULL_MS) {
      binFull = true; beep(600);
      Serial.println("ডাস্টবিন ভরে গেছে");
    }
  } else if (!irBlocked) {
    irSince = 0;
  }

  // ৫. আলো আর বাজার
  digitalWrite(GREEN_LED, !binFull && !service);
  digitalWrite(RED_LED, binFull && (now / 400) % 2);    // ভরা: লাল মিটমিট
  digitalWrite(YELLOW_LED, pos != CLOSED_DEG);          // ঢাকনা খোলা বা নড়ছে
  if (beepUntil && now >= beepUntil) { digitalWrite(BUZZER_PIN, LOW); beepUntil = 0; }
}
