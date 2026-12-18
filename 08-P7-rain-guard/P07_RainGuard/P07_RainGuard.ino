// প্রকল্প P7 (অধ্যায় ৪২) – বৃষ্টি-প্রহরী: বৃষ্টি নামলেই ঢাকনা বন্ধ, সংকেত, খাতা
// সংযোগ: বৃষ্টি VCC → 14, AO → 35 · সার্ভো → 13 · বাজার → 16 · বোতাম 17 ↔ GND
//        LED: লাল 25, সবুজ 26, হলুদ 27 (প্রতিটি ২২০ Ω)
#include <ESP32Servo.h>

// ---- সেটিং (P07_RainTest দিয়ে মেপে বসাও) ----
const int DRY_RAW = 4095, WET_RAW = 1200;      // বোর্ডের শুকনো আর পুরো ভেজা মান
const int RAIN_ON = 15, HEAVY = 50, RAIN_OFF = 5;  // ভেজা %: শুরু, জোর, থামা
const unsigned long OFF_MS = 300000;           // টানা ৫ মিনিট শুকনোর দিকে = থেমেছে
const int OPEN_DEG = 10, CLOSED_DEG = 100;     // ঢাকনার দুই কোণ
const unsigned long BEEP_EVERY = 30000, BEEP_FOR = 120000;  // ৩০ s পরপর, ২ মিনিট

// ---- পিন ----
const int RAIN_PIN = 35, RAIN_PWR = 14, SERVO_PIN = 13;
const int BUZZER_PIN = 16, BUTTON_PIN = 17;
const int RED_LED = 25, GREEN_LED = 26, YELLOW_LED = 27;

enum State { DRY, RAIN, AFTER };               // শুকনো · বৃষ্টি · থেমেছে (মানুষের অপেক্ষায়)
State state = DRY;
Servo cover;
int pos = OPEN_DEG, wetPct = 0, hits = 0, events = 0, maxWet = 0;
bool coverClosed = false, silenced = false;
unsigned long rainStart = 0, dryingSince = 0;

int readWetPct() {                             // অধ্যায় ১৬: ৫০ ms বিদ্যুৎ, ১৬ বার গড়
  digitalWrite(RAIN_PWR, HIGH);
  delay(50);
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogRead(RAIN_PIN);
  digitalWrite(RAIN_PWR, LOW);
  return constrain(map(s / 16, DRY_RAW, WET_RAW, 0, 100), 0, 100);
}

bool clicked() {                               // অধ্যায় ১৪-এর ডিবাউন্স
  static int last = HIGH;
  static unsigned long tEdge = 0;
  int now = digitalRead(BUTTON_PIN);
  if (now != last && millis() - tEdge > 40) {
    tEdge = millis(); last = now;
    return now == LOW;
  }
  return false;
}

void beepTimes(int n) {                        // n বার ছোট বিপ
  for (int i = 0; i < n; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delay(80);
    digitalWrite(BUZZER_PIN, LOW);  delay(120);
  }
}

void startRain(unsigned long now) {
  state = RAIN; coverClosed = true; silenced = false;
  rainStart = now; dryingSince = 0; maxWet = wetPct; events++;
  Serial.printf("বৃষ্টি শুরু (%d%% ভেজা) · %d নম্বর · ঢাকনা বন্ধ\n", wetPct, events);
}

void setup() {
  Serial.begin(115200);
  pinMode(RAIN_PWR, OUTPUT); digitalWrite(RAIN_PWR, LOW);
  pinMode(BUZZER_PIN, OUTPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(RED_LED, OUTPUT); pinMode(GREEN_LED, OUTPUT); pinMode(YELLOW_LED, OUTPUT);
  cover.setPeriodHertz(50);
  cover.attach(SERVO_PIN, 500, 2400);
  cover.write(pos);
}

void loop() {
  static unsigned long tCheck = 0, tMove = 0, lastBeep = 0;
  unsigned long now = millis();

  // ১. মাপা: শুকনো অবস্থায় প্রতি ২ s (প্রথম ফোঁটা ধরতে), ভেজা অবস্থায় প্রতি ১০ s
  unsigned long every = (state == DRY) ? 2000 : 10000;
  if (now - tCheck >= every) {
    tCheck = now;
    wetPct = readWetPct();
    maxWet = max(maxWet, wetPct);
    if (state == DRY) {                        // পরপর দুবার ভেজা হলে তবেই বৃষ্টি
      hits = (wetPct >= RAIN_ON) ? hits + 1 : 0;
      if (hits >= 2) startRain(now);
    } else if (wetPct >= RAIN_ON) {            // ভেজা: আবার বৃষ্টি বা চলছে
      if (state == AFTER) startRain(now);
      dryingSince = 0;
    } else if (wetPct < RAIN_OFF) {            // শুকিয়ে আসছে
      if (dryingSince == 0) dryingSince = now;
      if (state == RAIN && now - dryingSince >= OFF_MS) {
        state = AFTER;
        Serial.printf("বৃষ্টি থেমেছে: প্রায় %lu মিনিট, সর্বোচ্চ %d%% ভেজা\n",
                      (now - rainStart - OFF_MS) / 60000, maxWet);
      }
    } else dryingSince = 0;                    // ৫–১৫%: এখনো ভেজা, গোনা আবার শুরু
  }

  // ২. বোতাম: বৃষ্টিতে বাজার চুপ · থামার পর ঢাকনা খোলা · শুকনোয় হাতে খোলা-বন্ধ
  if (clicked()) {
    if (state == RAIN) silenced = true;
    else if (state == AFTER) { state = DRY; coverClosed = false; hits = 0; }
    else coverClosed = !coverClosed;
  }

  // ৩. ঢাকনা: লক্ষ্যের দিকে প্রতি ১০ ms-এ ১°
  int target = coverClosed ? CLOSED_DEG : OPEN_DEG;
  if (pos != target && now - tMove >= 10) {
    tMove = now;
    pos += (target > pos) ? 1 : -1;
    cover.write(pos);
  }

  // ৪. বাজার: বৃষ্টির প্রথম ২ মিনিট, ৩০ s পরপর; জোর বৃষ্টিতে বেশি বিপ
  if (state == RAIN && !silenced && now - rainStart < BEEP_FOR
      && (lastBeep == 0 || now - lastBeep >= BEEP_EVERY)) {
    lastBeep = now;
    beepTimes(wetPct >= HEAVY ? 4 : 2);
  }
  if (state != RAIN) lastBeep = 0;

  // ৫. আলো: সবুজ শুকনো · লাল বৃষ্টি (জোরে দ্রুত মিটমিট) · হলুদ থেমেছে
  bool fast = (now / 200) % 2, slow = (now / 600) % 2;
  digitalWrite(GREEN_LED, state == DRY);
  digitalWrite(RED_LED, state == RAIN && (wetPct < HEAVY || fast));
  digitalWrite(YELLOW_LED, state == AFTER && slow);
}
