// প্রকল্প P8 (অধ্যায় ৪৩) – গতি-শনাক্ত নিরাপত্তা ব্যবস্থা: মূল ফাইল (অবস্থা আর নিয়ম)
// ট্যাব: input.ino (সেন্সর, গোপন কোড) · display.ino (OLED) · ঘটনা লেখা এখানেই
// সংযোগ: P08_ZoneTest-এর মতো, সঙ্গে OLED SDA 21, SCL 22 · oled_art.h একই ফোল্ডারে
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
#include "oled_art.h"

// ---- সেটিং ----
const unsigned long EXIT_MS = 30000;       // পাহারা চালুর পর বের হওয়ার সময়
const unsigned long ENTRY_MS = 15000;      // দরজা খুলে কোড দেওয়ার সময়
const unsigned long CONFIRM_MS = 20000;  // ঘরের PIR: এর মধ্যে দ্বিতীয় সংকেত = নিশ্চিত
const unsigned long LONG_MOVE_MS = 10000;  // অথবা PIR টানা এতক্ষণ HIGH = কেউ নড়ছেই
const unsigned long SIREN_MAX = 180000;    // সাইরেন সর্বোচ্চ ৩ মিনিট
const unsigned long WARMUP_MS = 60000;     // PIR স্থির হওয়া (অধ্যায় ২০)
const int MAX_WRONG = 3;                   // এতবার ভুল কোডে কিছুক্ষণ তালা
const unsigned long LOCK_MS = 30000;

// ---- পিন ----
const int IR_PIN = 36, PIR_PIN = 39, BUTTON_PIN = 17, BUZZER_PIN = 16;
const int RED_LED = 25, GREEN_LED = 26, YELLOW_LED = 27;

enum State { OFF, EXIT_WAIT, ARMED, ENTRY_WAIT, ALARM };
enum Event { EV_ARM, EV_DISARM, EV_DOOR, EV_SUSPECT, EV_ALARM, EV_WRONG, EV_LOCK };
State state = OFF;
unsigned long tState = 0, lastRoom = 0, roomHighSince = 0;
unsigned long lockUntil = 0, messageAt = 0;
String code, entry;                        // আসল কোড (S/L), আর এখন যা দেওয়া হচ্ছে
int wrong = 0, alarms = 0;
bool doorNow = false, roomNow = false, roomEdge = false;
bool sirenOn = false, wrongMsg = false;
char cause[12] = "";

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Preferences prefs;

struct LogItem { uint8_t ev; uint32_t sec; };
LogItem logBook[8];                        // শেষ ৮টি ঘটনা (ঘুরে ঘুরে লেখা)
int logCount = 0;

// ---- অন্য ট্যাবের ফাংশন ----
void readZones(); char readPress(); void checkSerial();
void displayBegin(); void drawScreen();

void logEvent(Event e) {
  const char *names[] = {"ARM", "DISARM", "DOOR", "SUSPECT",
                         "ALARM", "WRONG", "LOCK"};
  logBook[logCount % 8] = {(uint8_t)e, millis() / 1000};
  logCount++;
  Serial.printf("%lu s · %s\n", millis() / 1000, names[e]);
}

void goTo(State s) { state = s; tState = millis(); }

void disarm() {                            // সঠিক কোড
  goTo(OFF); sirenOn = false; wrong = 0; cause[0] = 0;
  logEvent(EV_DISARM);
}

void startAlarm(const char *why) {
  goTo(ALARM); sirenOn = true; strncpy(cause, why, sizeof(cause) - 1);
  prefs.putInt("alarms", ++alarms);        // মোট কতবার: স্থায়ী মেমোরিতে
  logEvent(EV_ALARM);
}

void submitCode() {                        // ১.৫ s চুপ থাকলে দেওয়া কোড পরীক্ষা
  if (millis() < lockUntil) { entry = ""; return; }
  if (entry == code) {
    if (state != OFF) disarm();
  } else if (state != OFF) {
    wrong++; wrongMsg = true; messageAt = millis();
    logEvent(EV_WRONG);
    if (wrong >= MAX_WRONG) {              // তিনবার ভুল: ৩০ s কোড নেওয়া বন্ধ
      lockUntil = millis() + LOCK_MS; wrong = 0; logEvent(EV_LOCK);
    }
  }
  entry = "";
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT); pinMode(PIR_PIN, INPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT); pinMode(GREEN_LED, OUTPUT); pinMode(YELLOW_LED, OUTPUT);
  prefs.begin("p8guard", false);
  code = prefs.getString("code", "SLS");   // প্রথমবার: ছোট-লম্বা-ছোট
  alarms = prefs.getInt("alarms", 0);
  displayBegin();
  Serial.println("কোড বদলাতে (পাহারা বন্ধ অবস্থায়) লেখো: code SLLS");
}

void loop() {
  static unsigned long lastKey = 0;
  unsigned long now = millis(), inState = now - tState;
  readZones();
  checkSerial();

  char p = readPress();                    // 'S', 'L', 'H' (চেপে ধরা) বা 0
  if (p == 'H' && state == OFF && now >= WARMUP_MS) {   // চেপে ধরা: পাহারা চালু
    goTo(EXIT_WAIT); logEvent(EV_ARM); entry = "";
  }
  else if (p == 'S' || p == 'L') { entry += p; lastKey = now; }
  if (entry.length() && now - lastKey > 1500) submitCode();

  switch (state) {
    case OFF: break;
    case EXIT_WAIT:                        // বের হওয়ার সময়: দরজা খোলা চলবে
      if (inState >= EXIT_MS) goTo(ARMED);
      break;
    case ARMED:
      if (doorNow) { goTo(ENTRY_WAIT); logEvent(EV_DOOR); break; }  // দরজা: আগে কোড
      if (roomEdge) {                      // ঘরের PIR নতুন করে HIGH হলো
        if (lastRoom && now - lastRoom < CONFIRM_MS) { startAlarm("ROOM x2"); break; }
        logEvent(EV_SUSPECT);              // একবার: শুধু খাতায়, সাইরেন নয়
        lastRoom = now;
      }
      if (roomNow && now - roomHighSince > LONG_MOVE_MS) startAlarm("ROOM 10s");
      break;
    case ENTRY_WAIT:
      if (inState >= ENTRY_MS) startAlarm("DOOR");   // ঘরের PIR এ সময় উপেক্ষিত
      break;
    case ALARM:
      if (inState >= SIREN_MAX) sirenOn = false;  // প্রতিবেশীর কথা ভেবে থামা; লাল মিটমিট থাকে
      break;
  }
  if (state != ARMED || now - lastRoom > CONFIRM_MS) lastRoom = 0;

  // আলো আর শব্দ
  bool fast = (now / 150) % 2, slow = (now / 500) % 2;
  bool tick = (inState % 1000) < 50 || (state == ENTRY_WAIT && inState % 500 < 50);
  digitalWrite(GREEN_LED, state == OFF);
  digitalWrite(YELLOW_LED, (state == EXIT_WAIT || state == ENTRY_WAIT) && slow);
  digitalWrite(RED_LED, state == ARMED || (state == ALARM && fast));
  bool buzz = (state == ALARM && sirenOn && fast) ||
              ((state == EXIT_WAIT || state == ENTRY_WAIT) && tick);
  digitalWrite(BUZZER_PIN, buzz);

  static unsigned long tDraw = 0;
  if (now - tDraw >= 200) { tDraw = now; drawScreen(); }
}
