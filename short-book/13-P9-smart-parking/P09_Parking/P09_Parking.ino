// প্রকল্প P9 (অধ্যায় ৪৪) – স্মার্ট পার্কিং: মূল ফাইল (গেটের স্টেট মেশিন, গোনা)
// ট্যাব: sensors.ino (দুই সেন্সর, বোতাম) · display.ino (OLED)
// সংযোগ: P09_GateTest-এর মতো, সঙ্গে OLED 21/22, বাজার 16, বোতাম 17 ↔ GND
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>
#include <Preferences.h>
#include "oled_art.h"

// ---- সেটিং (P09_GateTest দিয়ে মেপে বসাও) ----
const int CAPACITY = 5;                    // মোট কয়টি গাড়ি রাখা যায়
const float INSIDE_CM = 12;                // ভেতরের সেন্সরে এর কম দূরত্ব = গাড়ি
const int DOWN_DEG = 10, UP_DEG = 95;      // গেট নামানো আর তোলা
const unsigned long PASS_TIMEOUT = 10000;  // গেট খোলার পর গাড়ি না গেলে
const unsigned long CLEAR_MS = 1000;  // দুই সেন্সর এতক্ষণ খালি = গাড়ি পেরিয়েছে

// ---- পিন ----
const int IR_PIN = 36, TRIG_PIN = 18, ECHO_PIN = 19, SERVO_PIN = 13;
const int R_PIN = 25, G_PIN = 26, B_PIN = 27, BUZZER_PIN = 16, BUTTON_PIN = 17;

enum State { IDLE, IN_OPEN, IN_PASS, OUT_OPEN, OUT_PASS };
State state = IDLE;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Servo gate;
Preferences prefs;
int parked = 0, entered = 0, left = 0, pos = DOWN_DEG;
bool outsideCar = false, insideCar = false, fullShown = false;
unsigned long tState = 0, clearSince = 0, messageAt = 0;
const uint8_t *message = nullptr; int messageW = 0;

// ---- অন্য ট্যাবের ফাংশন ----
void readSensors(); char readPress(); void displayBegin(); void drawScreen();

void setRGB(int r, int g, int b) {        // কমন-ক্যাথোড মডিউল (অধ্যায় ১৩)
  analogWrite(R_PIN, r); analogWrite(G_PIN, g); analogWrite(B_PIN, b);
}

void goTo(State s) { state = s; tState = millis(); clearSince = 0; }

void say(const uint8_t *word, int w) {    // নিচের সারিতে ৩ s বাংলা বার্তা
  message = word; messageW = w; messageAt = millis();
}

void saveCount() { prefs.putInt("parked", parked); }

bool bothClearFor(unsigned long ms) {     // দুই সেন্সর টানা খালি কতক্ষণ
  if (outsideCar || insideCar) { clearSince = 0; return false; }
  if (clearSince == 0) clearSince = millis();
  return millis() - clearSince >= ms;
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT); pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  gate.setPeriodHertz(50);
  gate.attach(SERVO_PIN, 500, 2400);
  gate.write(pos);
  prefs.begin("p9park", false);
  parked = prefs.getInt("parked", 0);      // বিদ্যুৎ গেলেও গোনা হারায় না
  displayBegin();
}

void loop() {
  static unsigned long tMove = 0;
  unsigned long now = millis(), inState = now - tState;
  readSensors();
  int freeSlots = CAPACITY - parked;

  switch (state) {
    case IDLE:
      if (outsideCar && !insideCar) {      // বাইরে থেকে গাড়ি এল
        if (freeSlots > 0) {
          goTo(IN_OPEN); say(ST_WELCOME, ST_WELCOME_W); fullShown = false;
        }
        else if (!fullShown) {             // জায়গা নেই: একবার বিপ
          say(ST_FULL, ST_FULL_W); fullShown = true;
          digitalWrite(BUZZER_PIN, HIGH); delay(300);
          digitalWrite(BUZZER_PIN, LOW);
        }
      } else if (insideCar && !outsideCar) {   // ভেতর থেকে বের হচ্ছে: সবসময় খোলে
        goTo(OUT_OPEN); say(ST_BYE, ST_BYE_W);
      }
      if (!outsideCar) fullShown = false;
      break;
    case IN_OPEN:                          // ঢোকার পথে: ভেতরের সেন্সর দেখার অপেক্ষা
      if (insideCar) goTo(IN_PASS);
      else if (inState > PASS_TIMEOUT && bothClearFor(0)) goTo(IDLE);  // ফিরে গেছে
      break;
    case IN_PASS:                          // দুই সেন্সর খালি হলে: ঢুকেছে
      if (bothClearFor(CLEAR_MS)) {
        parked = min(parked + 1, CAPACITY); entered++; saveCount();
        Serial.printf("ঢুকল · ভেতরে %d · খালি %d\n", parked, CAPACITY - parked);
        goTo(IDLE);
      }
      break;
    case OUT_OPEN:  // বের হওয়ার পথে: বাইরের সেন্সর দেখার অপেক্ষা
      if (outsideCar) goTo(OUT_PASS);
      else if (inState > PASS_TIMEOUT && bothClearFor(0)) goTo(IDLE);
      break;
    case OUT_PASS:
      if (bothClearFor(CLEAR_MS)) {
        parked = max(parked - 1, 0); left++; saveCount();
        Serial.printf("বের হলো · ভেতরে %d · খালি %d\n", parked, CAPACITY - parked);
        goTo(IDLE);
      }
      break;
  }

  // বোতাম: হাতে সংশোধন (ছোট চাপ −১, লম্বা চাপ +১)
  char p = readPress();
  if (p == 'S' && parked > 0) { parked--; saveCount(); }
  if (p == 'L' && parked < CAPACITY) { parked++; saveCount(); }

  // গেট: খোলা অবস্থায় উঠবে; নামবে শুধু অপেক্ষায় আর পথ খালি থাকলে
  bool wantUp = state != IDLE || (outsideCar && freeSlots > 0) || insideCar;
  int target = wantUp ? UP_DEG : DOWN_DEG;
  if (pos != target && now - tMove >= 6) {
    tMove = now;
    pos += (target > pos) ? 1 : -1;
    gate.write(pos);
  }

  // RGB: সবুজ জায়গা আছে · লাল পূর্ণ · হলুদ মিটমিট গেট খোলা/নড়ছে
  bool moving = pos != DOWN_DEG, blink = (now / 300) % 2;
  if (moving)             setRGB(blink ? 255 : 0, blink ? 120 : 0, 0);
  else if (freeSlots > 0) setRGB(0, 160, 0);
  else                    setRGB(255, 0, 0);

  static unsigned long tDraw = 0;
  if (now - tDraw >= 200) { tDraw = now; drawScreen(); }
}
