// প্রকল্প P19 (ছোট বই, অধ্যায় ১৩) – পানির মান: pH, ঘোলাভাব, TDS, পানির তাপ, বাতাসের আর্দ্রতা
// ট্যাব: probes.ino (1-Wire, অ্যানালগ গড়, সূত্র) · display.ino (OLED, RGB, বাজার, বোতাম)
//        web.ino (Wi-Fi, ফোনের ওয়েবপাতা) · secrets.h আর oled_art.h একই ফোল্ডারে
// সংযোগ: pH Po → ১k/২k বিভাজক → 35 · ঘোলাভাব AO → ১k/২k → 32 · TDS A → 33, VCC → 14
//        DS18B20 DQ → 18 (৫ kΩ পুল-আপ) · DHT11 → 4 · OLED 21/22
//        RGB 25/26/27 · বাজার 16 · বোতাম 17
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include "secrets.h"
#include "oled_art.h"

// ---- সেটিং: সীমা (বাংলাদেশের খাবার পানির মান; TDS-এ WHO-র স্বাদের মাপ) ----
const float PH_LOW = 6.5, PH_HIGH = 8.5;          // এর ভেতরে: ঠিক আছে
const float TDS_GOOD = 600, TDS_MAX = 1000;       // ppm: ৬০০ পর্যন্ত ভালো, ১০০০-এর বেশি নয়
const float TURB_WARN = 3, TURB_BAD = 10;         // ঘোলাভাব সূচক %
const unsigned long CYCLE_MS = 5000;              // প্রতি ৫ s এক দফা মাপ

// ---- পিন ----
const int PH_PIN = 35, TURB_PIN = 32, TDS_PIN = 33, TDS_PWR = 14;
const int OW_PIN = 18, DHT_PIN = 4;
const int LED_R = 25, LED_G = 26, LED_B = 27, BUZZER_PIN = 16, BUTTON_PIN = 17;

// ---- ক্যালিব্রেশন: স্থায়ী মেমোরিতে থাকে, Serial আদেশে বদলায় ----
float ph686 = 1650, ph400 = 1995;                 // বাফারে মাপা mV (বিভাজকের পরে)
float clearMv = 2800;                             // পরিষ্কার পানিতে ঘোলাভাব-সেন্সরের mV
float tdsK = 1.0;                                 // TDS কলমের সঙ্গে মেলানোর গুণক

enum Grade { G_OK, G_WARN, G_BAD, G_NONE };
float phVal = NAN, turbPct = NAN, tdsPpm = NAN, waterC = NAN, airC = NAN, airHum = NAN;
float phMv = 0, turbMv = 0, tdsMv = 0, tdsRaw = 0;   // কাঁচা মান (ক্যালিব্রেশনের জন্য)
Grade gPh = G_NONE, gTurb = G_NONE, gTds = G_NONE, overall = G_NONE;
int page = 0;

Preferences prefs;
WebServer server(80);
DHT dht(DHT_PIN, DHT11);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ---- অন্য ট্যাবের ফাংশন ----
bool dsStart(); float dsRead(); float readMv(int pin, int n);
float phFromMv(float, float); float turbFromMv(float); float tdsFromMv(float, float);
void displayBegin(); void drawScreen(); void outputs(); void handleButton();
void netBegin(); void netLoop();

Grade worse(Grade a, Grade b) { return a == G_NONE ? b : b == G_NONE ? a : max(a, b); }

Grade band(float v, float okMax, float warnMax) {   // কম মানেই ভালো এমন মাপের জন্য
  return isnan(v) ? G_NONE : v <= okMax ? G_OK : v <= warnMax ? G_WARN : G_BAD;
}

void gradeAll() {
  gPh = isnan(phVal) ? G_NONE : (phVal >= PH_LOW && phVal <= PH_HIGH) ? G_OK
      : (phVal >= PH_LOW - 0.5 && phVal <= PH_HIGH + 0.5) ? G_WARN : G_BAD;
  gTds = band(tdsPpm, TDS_GOOD, TDS_MAX);
  gTurb = band(turbPct, TURB_WARN, TURB_BAD);
  overall = worse(worse(gPh, gTds), gTurb);
}

// তিন ধাপের মাপ: (০) পানির তাপ মাপতে বলো · (১) ৮০০ ms পর তাপ, pH, ঘোলাভাব
// (TDS তখন বন্ধ, তাই pH-এ ব্যাঘাত নেই) · (২) TDS চালু করে ৩০০ ms পর পড়ো, আবার বন্ধ
void measure(unsigned long now) {
  static int step = 0;
  static unsigned long tStep = 0;
  if (step == 0 && now - tStep >= CYCLE_MS) {
    dsStart(); tStep = now; step = 1;
  } else if (step == 1 && now - tStep >= 800) {
    float t = dsRead();
    waterC = t;                                   // NAN হলে "--" দেখাবে, হিসাবে ২৫ °C ধরা হবে
    phMv = readMv(PH_PIN, 40);   phVal = phFromMv(phMv, waterC);
    turbMv = readMv(TURB_PIN, 40); turbPct = turbFromMv(turbMv);
    float h = dht.readHumidity(), a = dht.readTemperature();
    if (!isnan(h) && !isnan(a)) { airHum = h; airC = a; }
    digitalWrite(TDS_PWR, HIGH); tStep = now; step = 2;
  } else if (step == 2 && now - tStep >= 300) {
    tdsMv = readMv(TDS_PIN, 40);
    digitalWrite(TDS_PWR, LOW);
    tdsRaw = tdsFromMv(tdsMv, waterC);            // গুণক ছাড়া
    tdsPpm = tdsRaw * tdsK;
    gradeAll();
    Serial.printf("%lu,%.2f,%.1f,%.0f,%.1f,%.1f,%.0f,%d\n", now / 1000,   // CSV সারি
                  phVal, turbPct, tdsPpm, waterC, airC, airHum, overall);
    tStep = now - 1100; step = 0;                 // পরের দফা ৫ s পরে শুরু
  }
}

// Serial আদেশ: cal7 · cal4 · clear · tds 342 · show
void checkSerial() {
  if (!Serial.available()) return;
  String c = Serial.readStringUntil('\n');
  c.trim();
  if (c == "cal7")       { ph686 = phMv;   prefs.putFloat("ph686", ph686); }
  else if (c == "cal4")  { ph400 = phMv;   prefs.putFloat("ph400", ph400); }
  else if (c == "clear") { clearMv = turbMv; prefs.putFloat("clear", clearMv); }
  else if (c.startsWith("tds ") && tdsRaw > 1) {
    tdsK = c.substring(4).toFloat() / tdsRaw; prefs.putFloat("tdsK", tdsK);
  } else if (c != "show") {
    Serial.println("আদেশ: cal7, cal4, clear, tds <কলমের মান>, show");
    return;
  }
  if (fabs(ph686 - ph400) < 100) Serial.println("সাবধান: দুই বাফারের তফাত খুব কম");
  Serial.printf("pH6.86=%.0f mV, pH4.00=%.0f mV, পরিষ্কার=%.0f mV, TDS গুণক=%.3f\n",
                ph686, ph400, clearMv, tdsK);
}

void setup() {
  Serial.begin(115200);
  int outs[] = {LED_R, LED_G, LED_B, BUZZER_PIN, TDS_PWR};
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(OW_PIN, OUTPUT_OPEN_DRAIN);             // 1-Wire: শুধু টেনে নামায়, ছাড়লে পুল-আপ
  digitalWrite(OW_PIN, HIGH);
  analogSetAttenuation(ADC_11db);                 // ০–৩.১ V পর্যন্ত মাপা যায়
  prefs.begin("p19", false);
  ph686 = prefs.getFloat("ph686", ph686); ph400 = prefs.getFloat("ph400", ph400);
  clearMv = prefs.getFloat("clear", clearMv); tdsK = prefs.getFloat("tdsK", tdsK);
  dht.begin();
  Wire.begin(21, 22);
  displayBegin();
  netBegin();
  Serial.println("সময়(s),pH,ঘোলাভাব%,TDS(ppm),পানি°C,বাতাস°C,আর্দ্রতা%,মান");
}

void loop() {
  unsigned long now = millis();
  static unsigned long tDraw = 0;
  measure(now);
  checkSerial();
  handleButton();
  outputs();
  netLoop();
  if (now - tDraw >= 250) { tDraw = now; drawScreen(); }
}
