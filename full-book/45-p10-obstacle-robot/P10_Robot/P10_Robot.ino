// প্রকল্প P10 (অধ্যায় ৪৫) – বাধা এড়ানো রোবট: মূল ফাইল (স্টেট মেশিন)
// ট্যাব: motion.ino (চাকা) · sense.ino (HC-SR04, IR, বোতাম)
// সংযোগ: P10_DriveTest-এর মতো, সঙ্গে বাজার 16 · চলার সময় USB খোলা,
//        L298N +5V → ESP32 VIN (USB লাগানো থাকলে এই তার খুলে রাখো)
#include <Preferences.h>

// ---- সেটিং ----
const int CRUISE = 190, SLOW = 120, TURN_SPEED = 160;   // ডিউটি (০–২৫৫)
const float STOP_CM = 20, SLOW_CM = 45;      // এর কমে থামো · এর কমে ধীরে
const unsigned long BACK_MS = 350;           // পিছিয়ে আসার সময়
const unsigned long STUCK_MS = 2500;         // দূরত্ব না বদলালে = আটকে গেছে
const int MAX_AVOIDS = 5;                    // ১৫ s-এ এতবার এড়ানো = ফাঁদে
const unsigned long AVOID_WINDOW = 15000;

// ---- পিন ----
const int ENA = 32, IN1 = 33, IN2 = 25, IN3 = 26, IN4 = 27, ENB = 13;
const int TRIG_PIN = 18, ECHO_PIN = 19, IR_PIN = 36;
const int BUZZER_PIN = 16, BUTTON_PIN = 17;

enum State { WAIT, COUNTDOWN, CRUISE_ST, BACKUP, LOOK_L, LOOK_R, TURN, TRAPPED };
State state = WAIT;
Preferences prefs;
int trim = 0, lookMs = 250, avoids = 0;
float frontCm = 400, distL = 0, distR = 0;   // ৪০০ = সামনে কিছু নেই
bool irNear = false, frontNear = false, turnLeft = false;
unsigned long tState = 0, stepMs = 0, firstAvoid = 0, beepUntil = 0, nextBeep = 0;
float refCm = 0; unsigned long refAt = 0;   // আটকে যাওয়া বোঝার জন্য

// ---- অন্য ট্যাবের ফাংশন ----
void drive(int l, int r); void stopMotors(); void readSensors();
float measureCm(); char readPress();

void goTo(State s, unsigned long ms = 0) {
  state = s; tState = millis(); stepMs = ms;
  nextBeep = tState; refCm = -100;          // নতুন অবস্থায় ঘড়ি নতুন করে
}
bool stepDone() { return millis() - tState >= stepMs; }
void beep(unsigned long ms) {
  digitalWrite(BUZZER_PIN, HIGH); beepUntil = millis() + ms;
}

void startAvoid() {                           // বাধা: গুনে দেখো, তারপর পিছাও
  unsigned long now = millis();
  if (now - firstAvoid > AVOID_WINDOW) { firstAvoid = now; avoids = 0; }
  if (++avoids >= MAX_AVOIDS) { stopMotors(); goTo(TRAPPED); return; }
  stopMotors(); beep(60);
  goTo(BACKUP, BACK_MS + 80);                 // প্রথম ৮০ ms থেমে, তারপর পেছনে
}

void decide() {                               // এখন মুখ ডানে ৪৫°
  if (distR >= distL && distR > STOP_CM) goTo(CRUISE_ST);            // ডানেই চলো
  else if (distL > STOP_CM) { turnLeft = true;  goTo(TURN, 2 * lookMs); }
  else { turnLeft = false; goTo(TURN, 3 * lookMs); }                // উল্টো দিকে
}

void setup() {
  Serial.begin(115200);
  int outs[] = {IN1, IN2, IN3, IN4, TRIG_PIN, BUZZER_PIN};
  for (int p : outs) pinMode(p, OUTPUT);
  pinMode(ECHO_PIN, INPUT); pinMode(IR_PIN, INPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  stopMotors();
  prefs.begin("p10", true);                   // DriveTest-এ মাপা মান
  trim = prefs.getInt("trim", 0);
  lookMs = prefs.getInt("look", 250);
  Serial.printf("P10 তৈরি · ট্রিম %d%% · ৪৫° = %d ms · বোতাম চাপো\n", trim, lookMs);
}

void loop() {
  unsigned long now = millis();
  readSensors();
  if (readPress() == 'S') {                  // যেকোনো সময় ছোট চাপ: চালু/থামো
    if (state == WAIT) { goTo(COUNTDOWN, 3000); avoids = 0; }
    else { stopMotors(); goTo(WAIT); }
  }

  switch (state) {
    case WAIT: stopMotors(); break;
    case COUNTDOWN:                           // ৩ s: হাত সরিয়ে নাও
      if (now >= nextBeep) { beep(80); nextBeep += 1000; }
      if (stepDone()) goTo(CRUISE_ST);
      break;
    case CRUISE_ST: {
      if (irNear || frontNear) { startAvoid(); break; }
      float d = constrain(frontCm, STOP_CM, SLOW_CM);    // কাছে এলে ধীরে
      int sp = map(d, STOP_CM, SLOW_CM, SLOW, CRUISE);
      drive(sp, sp);
      if (frontCm > 200 || fabs(frontCm - refCm) > 2) {
        refCm = frontCm; refAt = now;
      }
      else if (now - refAt > STUCK_MS) startAvoid();   // দূরত্ব বদলায় না: আটকে গেছে
      break;
    }
    case BACKUP:
      if (now - tState < 80) stopMotors(); else drive(-SLOW, -SLOW);
      if (stepDone()) goTo(LOOK_L, lookMs);
      break;
    case LOOK_L:                              // বাঁয়ে ৪৫° ঘুরে মাপো
      drive(-TURN_SPEED, TURN_SPEED);
      if (stepDone()) { stopMotors(); distL = measureCm(); goTo(LOOK_R, 2 * lookMs); }
      break;
    case LOOK_R:                              // ডানে ৯০° ঘুরে (মুখ ডানে ৪৫°) মাপো
      drive(TURN_SPEED, -TURN_SPEED);
      if (stepDone()) {
        stopMotors(); distR = measureCm();
        Serial.printf("বাঁয়ে %.0f · ডানে %.0f সেমি\n", distL, distR);
        decide();
      }
      break;
    case TURN:
      if (turnLeft) drive(-TURN_SPEED, TURN_SPEED);
      else          drive(TURN_SPEED, -TURN_SPEED);
      if (stepDone()) { stopMotors(); goTo(CRUISE_ST); }
      break;
    case TRAPPED:                             // ফাঁদে: থেমে সাহায্য চাও
      stopMotors();
      if (now >= nextBeep) { beep(300); nextBeep += 2000; }
      break;
  }
  if (beepUntil && now >= beepUntil) { digitalWrite(BUZZER_PIN, LOW); beepUntil = 0; }
}
