// প্রকল্প P18 (অধ্যায় ৫৪) – আবহাওয়া-ভিত্তিক সেচ
// গাছের দৈনিক চাহিদা + বৃষ্টি + পূর্বাভাস + মাটি → পানি দেব কি না, কতটা
// ট্যাব: sense (মাপা) · clock (সময়) · weather (চাহিদা, পূর্বাভাস)
//        decide (সিদ্ধান্ত, পাম্প) · display (পর্দা, আলো, বোতাম)
// সংযোগ: DHT11 4 · মাটি AO 32 · বৃষ্টি AO 35 (দুটোর VCC 14)
//        রিলে 23 → পাম্প · LED 25/26/27 · বাজার 16 · বোতাম 17 · OLED 21/22
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <DHT.h>
#include <Preferences.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>
#include "secrets.h"
#include "oled_art.h"

// ---- সেটিং: জায়গা, ফসল, টব ----
const float LAT = 23.8, LON = 90.4;         // ঢাকা; নিজের জায়গা বসাও
const float KC = 1.15;                      // টমেটো, মাঝের পর্যায় (FAO-56)
const float POT_CM = 25;                    // টবের মুখের ব্যাস, সেমি
const int WATER_HOUR = 6;                   // সকাল ৬টায় সিদ্ধান্ত
const int SOIL_WET = 60;                    // মাটি এর বেশি % = যথেষ্ট ভেজা
const int SOIL_DRY = 35;                    // এর কম % = খুব শুকনো
const float SKIP_MM = 5, SKIP_PROB = 70;    // আজ ≥৫ মিমি বা ≥৭০% = বাদ
const int MAX_ML = 600;                     // এক দিনে এর বেশি নয়
const unsigned long PULSE_MS = 8000;        // এক ধাপে ৮ s পানি
const unsigned long SOAK_MS = 60000;        // তারপর ১ মিনিট শুষতে দাও
const int FIXED_ML = 500;                   // তুলনা: রোজ বাঁধা পরিমাণ দিলে

// ---- পিন ----
const int DHT_PIN = 4, SOIL_PIN = 32, RAIN_PIN = 35, SENSOR_PWR = 14;
const int RELAY_PIN = 23, LED_R = 25, LED_G = 26, LED_Y = 27;
const int BUZZER_PIN = 16, BUTTON_PIN = 17;

enum Decision { D_WAIT, D_WATER, D_SKIP_RAIN, D_SKIP_WET, D_SKIP_FCAST,
                D_DONE, D_FAULT };
Decision decision = D_WAIT;
float tempC = NAN, tMin = 99, tMax = -99;   // আজকের তাপ, সর্বনিম্ন, সর্বোচ্চ
float yMin = NAN, yMax = NAN;               // গতকালের
int soilPct = -1, rainRaw = 4095;
bool rainNow = false;
unsigned long lastRainMs = 0;               // শেষ কবে বৃষ্টি টের পেলাম
float fcMm = NAN, fcProb = NAN;             // পূর্বাভাস: আজ মিমি, সম্ভাবনা %
float needMl = 0, givenMl = 0;              // আজকের চাহিদা, আজ দেওয়া
float savedMl = 0;                          // বাঁধা নিয়মের তুলনায় মোট বাঁচানো
float flowMlS = 25;
int soilDryRaw = 3200, soilWetRaw = 1300;

DHT dht(DHT_PIN, DHT11);
Preferences prefs;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ---- অন্য ট্যাবের ফাংশন ----
void readSensors(); int hourNow(); int dayOfYear(); void clockBegin();
void serialClock(); void dailyRoll(); float et0Mm(float lo, float hi, int doy);
float potMl(float mm); bool fetchForecast(); void decide(); void pumpTask();
void startWatering(float ml);
void displayBegin(); void drawScreen(); void outputs(); void handleButton();

void setup() {
  Serial.begin(115200);
  int outs[] = {RELAY_PIN, LED_R, LED_G, LED_Y, BUZZER_PIN, SENSOR_PWR};
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }   // পাম্প বন্ধ
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  dht.begin();
  prefs.begin("p18", false);                // P18_PumpFlow-এ মাপা মান
  flowMlS = prefs.getFloat("flow", 25);
  soilDryRaw = prefs.getInt("dry", 3200);
  soilWetRaw = prefs.getInt("wet", 1300);
  savedMl = prefs.getFloat("saved", 0);
  displayBegin();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);         // অপেক্ষা নয়: নেট ছাড়াও চলবে
  clockBegin();
}

void loop() {
  unsigned long now = millis();
  static unsigned long tSense = 0, tFc = 0, tDraw = 0, tClock = 0;
  static bool fcNeeded = true;
  serialClock();                            // নেট না থাকলে হাতে সময়
  if (now - tSense >= 10000) { tSense = now; readSensors(); }
  bool online = WiFi.status() == WL_CONNECTED;
  if (online && (fcNeeded || now - tFc >= 1800000)) {   // ৩০ মিনিটে একবার
    tFc = now;
    fcNeeded = !fetchForecast();            // না পেলে পরের বার আবার
  }
  if (now - tClock >= 20000) { tClock = now; dailyRoll(); decide(); }
  pumpTask();                               // পানি দেওয়া চলছে কি না, ধাপে ধাপে
  handleButton();
  outputs();
  if (now - tDraw >= 500) { tDraw = now; drawScreen(); }
}
