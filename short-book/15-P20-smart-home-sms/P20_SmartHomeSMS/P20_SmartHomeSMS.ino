// প্রকল্প P20 (ছোট বই, অধ্যায় ১৪) – স্মার্ট হোম: বেসিক ফোনের SMS আর মিসড কলে বাতি, বিদ্যুৎ সাশ্রয়
// ট্যাব: sms.ino (SIM800L: AT আদেশ, SMS পড়া-পাঠানো, মিসড কল) · energy.ino (নিয়ম, শক্তির হিসাব)
//        display.ino (OLED, বোতাম, বাজার) · secrets.h (মালিকের নম্বর) · oled_art.h
// সংযোগ: রিলে IN → 23 (বাতি ১) · হলুদ LED 27 (বাতি ২) · সবুজ LED 26 (বাতি ৩)
//        লাল LED 25 (অপচয়) · PIR → 39 · LDR AO → 34 · OLED 21/22
//        SIM800L TXD → 32, RXD ← ১ kΩ ← 33 · বাজার 16 · বোতাম 17
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"
#include "oled_art.h"

// ---- সেটিং ----
const unsigned long EMPTY_MS = 300000;      // ঘর ৫ মিনিট ফাঁকা হলে বাতি ১ বন্ধ (পরীক্ষায় ৩০০০০ করো)
const unsigned long NIGHT_MAX_MS = 14400000; // বারান্দার বাতি টানা ৪ ঘণ্টার বেশি নয়
const unsigned long FORGOT_MAX_MS = 28800000; // "ভুলে জ্বলে থাকত" ধরা হবে সর্বোচ্চ ৮ ঘণ্টা
const int DAY_FULL = 70, DAY_ON = 50;        // আলো %: ৭০+ টেবিল-বাতি বন্ধ · ৫০+ দিন
const int LIGHT_DARK = 3800, LIGHT_BRIGHT = 300;   // LDR-এর নিজের মান (অধ্যায় ১০-এর মতো মাপো)
const float TK_PER_KWH = 10.63;              // গড় খুচরা দাম, টাকা/kWh
const int SMS_DAY_MAX = 20;                  // দিনে সর্বোচ্চ উত্তর-SMS (খরচ সীমিত)

// ---- পিন ----
const int RELAY_PIN = 23, LED_Y = 27, LED_G = 26, LED_R = 25;
const int PIR_PIN = 39, LDR_PIN = 34, BUZZER_PIN = 16, BUTTON_PIN = 17;
const int GSM_RX = 32, GSM_TX = 33;

// মডেলের প্রতিটি বাতি একটি আসল বাল্বের প্রতিনিধি: তার ওয়াট দিয়ে হিসাব
struct Light {
  const char *name; int pin; bool dimmable; float watts;
  bool on; int duty;                          // চাওয়া হয়েছে কি না · আসল উজ্জ্বলতা ০–২৫৫
  bool forgot; unsigned long offAt;           // নিয়ম বন্ধ করেছে, তারপর কেউ জ্বালায়নি
  double wh, savedWh;
};
Light L[3] = {{"L1", RELAY_PIN, false, 12},    // বসার ঘর: রিলে, ১২ W ধরা
               {"L2", LED_Y, true, 9},          // পড়ার টেবিল: মৃদু করা যায়
               {"L3", LED_G, true, 5}};         // বারান্দা

bool autoMode = true, netOk = false, pirReady = false;
int lightPct = 0, csq = 0, smsToday = 0, page = 0;
unsigned long lastMotion = 0, countSince = 0;
String lastCmd = "-";

HardwareSerial gsm(2);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ---- অন্য ট্যাবের ফাংশন ----
void gsmBegin(); void gsmLoop(); void sendSms(const String &to, const String &text);
void rules(unsigned long now); void addEnergy(unsigned long dtMs); void resetCount();
String statusText(); String reportText(); double totalWh(); double totalSaved();
void displayBegin(); void drawScreen(); void handleButton(); void chirp(int n);

void apply(Light &l) {                        // অবস্থা অনুযায়ী পিনে লেখা
  if (l.dimmable) analogWrite(l.pin, l.on ? l.duty : 0);
  else digitalWrite(l.pin, l.on ? HIGH : LOW);
}

void setLight(int i, bool on, const char *why) {   // মানুষ (SMS, কল, বোতাম) বা নিয়ম
  Light &l = L[i];
  if (l.on == on) return;
  l.on = on;
  if (on) { l.duty = 255; l.forgot = false; }
  apply(l);
  Serial.printf("%s %s (%s)\n", l.name, on ? "চালু" : "বন্ধ", why);
}

void readSensors(unsigned long now) {
  if (!pirReady && now > 60000) pirReady = true;   // PIR প্রথম ১ মিনিট স্থির হয়
  if (pirReady && digitalRead(PIR_PIN) == HIGH) lastMotion = now;
  int raw = analogRead(LDR_PIN);
  lightPct = constrain(map(raw, LIGHT_DARK, LIGHT_BRIGHT, 0, 100), 0, 100);
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT); pinMode(LED_R, OUTPUT); pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  for (Light &l : L) apply(l);                  // শুরুতে সব বন্ধ
  Wire.begin(21, 22);
  displayBegin();
  gsmBegin();                                   // প্রায় ৫ সেকেন্ড লাগে
  countSince = lastMotion = millis();
}

void loop() {
  unsigned long now = millis();
  static unsigned long tRule = 0, tDraw = 0;
  gsmLoop();                                    // SMS আর কল সবচেয়ে আগে
  handleButton();
  if (now - tRule >= 1000) {                    // প্রতি সেকেন্ডে: মাপ, নিয়ম, শক্তির হিসাব
    addEnergy(now - tRule);
    tRule = now;
    readSensors(now);
    rules(now);
  }
  bool waste = L[0].on && now - lastMotion > 60000;   // খালি ঘরে বাতি: লাল মিটমিট
  digitalWrite(LED_R, waste && (now / 500) % 2);
  if (now - tDraw >= 300) { tDraw = now; drawScreen(); }
}
