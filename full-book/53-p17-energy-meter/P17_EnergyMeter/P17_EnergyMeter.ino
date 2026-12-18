// প্রকল্প P17 (অধ্যায় ৫৩) – শক্তি-মিটার: V, A, W; Wh আর টাকা; স্ট্যান্ডবাই; কাটা
// ট্যাব: meter.ino (INA219, শক্তি যোগ করা) · guard.ino (অবস্থা, কাটা, ভুলে চালু)
//        web.ino (ড্যাশবোর্ড, রিলে, ট্যারিফ) · display.ino (পর্দা, আলো, বাজার, বোতাম)
// সংযোগ: INA219 21/22 (0x40) · রিলে 23 (লোডের + পথে) · LED 25/26/27
//        বাজার 16 · বোতাম 17 · OLED 21/22 (0x3C)
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"
#include "oled_art.h"

// ---- সেটিং (৫ V-এর ছোট লোডের জন্য; ডিসি ছাড়া কখনো নয়) ----
const float R_SHUNT = 0.1;                  // INA219 মডিউলের শান্ট, ওহমে
const float NONE_MW = 10, ON_MW = 300;      // এর কম = কিছু চলছে না · এর বেশি = চলছে
const float TRIP_MA = 1200;                 // এর বেশি বিদ্যুৎ…
const unsigned long TRIP_MS = 300;          // …এতক্ষণ টানা থাকলে রিলে কেটে দেয়
const unsigned long LEFT_ON_MS = 1800000;   // ৩০ মিনিট টানা চলছে = "ভুলে চালু?"
const unsigned long SAMPLE_MS = 200;        // প্রতি ০.২ s মাপ আর যোগ
const unsigned long HIST_MS = 5000;         // প্রতি ৫ s রেখার এক বিন্দু
const int HIST_N = 120;                     // ১২০ × ৫ s = ১০ মিনিট
float tkPerKwh = 10.63;                     // ২০২৬-এর গড় খুচরা দাম; ওয়েব থেকে বদলাও

// ---- পিন ----
const int RELAY_PIN = 23, LED_R = 25, LED_G = 26, LED_Y = 27;
const int BUZZER_PIN = 16, BUTTON_PIN = 17;

enum PState { P_NONE, P_STBY, P_ON, P_CUT, P_TRIP };
PState state = P_NONE;
float busV = 0, mA = 0, mW = 0, peakMa = 0;
double energyWh = 0, standbyWh = 0;         // মোট শক্তি · তার মধ্যে স্ট্যান্ডবাইয়ে
unsigned long countSince = 0, onSince = 0, tripAt = 0;   // শুরু · টানা চলা · কাটা
float hoursBase = 0;                        // আগের চালুগুলোতে কত ঘণ্টা গোনা হয়েছে
bool relayOn = true, inaOk = false, leftOn = false;
uint16_t hist[HIST_N];                      // mW ÷ ১০, বৃত্তাকার
int histHead = 0, histCount = 0;

Preferences prefs;
WebServer server(80);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ---- অন্য ট্যাবের ফাংশন ----
bool inaBegin(); bool readMeter(); void addEnergy(unsigned long dtMs);
void guard(unsigned long now); void setRelay(bool on); void resetCount();
void resetTrip();
void netBegin(); void displayBegin(); void drawScreen(); void outputs();
void handleButton(); float monthTk(); float hoursCounted();

void setup() {
  Serial.begin(115200);
  int outs[] = {RELAY_PIN, LED_R, LED_G, LED_Y, BUZZER_PIN};
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Wire.begin(21, 22);
  displayBegin();
  inaOk = inaBegin();
  prefs.begin("p17", false);                // আগের হিসাব আর দাম
  energyWh = prefs.getDouble("wh", 0);
  standbyWh = prefs.getDouble("sbwh", 0);
  hoursBase = prefs.getFloat("h", 0);
  tkPerKwh = prefs.getFloat("tk", tkPerKwh);
  countSince = millis();
  setRelay(true);                           // চালুতে লোড চালু
  netBegin();
}

void loop() {
  unsigned long now = millis();
  static unsigned long tSample = 0, tHist = 0, tSave = 0, tDraw = 0;
  server.handleClient();
  if (now - tSample >= SAMPLE_MS) {
    unsigned long dt = now - tSample;
    tSample = now;
    inaOk = readMeter();
    if (inaOk) addEnergy(dt);
    guard(now);                             // অবস্থা, কাটা, ভুলে চালু
  }
  if (now - tHist >= HIST_MS) {             // ১০ মিনিটের রেখা
    tHist = now;
    hist[histHead] = constrain(mW / 10, 0, 65535);
    histHead = (histHead + 1) % HIST_N;
    if (histCount < HIST_N) histCount++;
  }
  if (now - tSave >= 600000) {              // ১০ মিনিটে একবার স্থায়ী মেমোরিতে
    tSave = now;
    prefs.putDouble("wh", energyWh); prefs.putDouble("sbwh", standbyWh);
    prefs.putFloat("h", hoursCounted());
  }
  handleButton();
  outputs();
  if (now - tDraw >= 500) { tDraw = now; drawScreen(); }
}
