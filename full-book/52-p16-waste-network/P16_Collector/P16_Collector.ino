// প্রকল্প P16 (অধ্যায় ৫২) – সংগ্রাহক: সব বিনের খবর এক জায়গায়, কোনটি আগে, কোন পথে
// ট্যাব: route.ino (বাছাই আর নিকটতম-প্রতিবেশী পথ) · web.ino (তালিকার পাতা)
// সংযোগ: শুধু OLED 21/22 (আর USB)। সব বিন-নোড একই Wi-Fi-তে।
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"

// ---- সেটিং: বিনের নাম আর ডিপো (০, ০) থেকে মিটারে অবস্থান (স্কুলের মানচিত্র) ----
struct Bin { const char *name; float x, y; };
Bin BINS[] = {{"bin1", 40, 10}, {"bin2", 15, 60}, {"bin3", 70, 55}, {"sim4", 90, 20}};
const int N_BINS = sizeof(BINS) / sizeof(BINS[0]);   // "sim…" = নকল বিন (পরীক্ষায়)
const int PICK = 60;                        // জরুরি-মান এর বেশি হলে আজকের তালিকায়
const unsigned long POLL_MS = 30000;        // প্রতি ৩০ s সব বিনের খবর

struct BinData {
  bool online; int score, state, fill; float hrs; IPAddress ip;
  unsigned long seenAt; int fails;
};
BinData data[N_BINS];
int order[N_BINS], route[N_BINS], routeLen = 0;   // জরুরি-ক্রম · আজকের পথ
float routeM = 0, allM = 0;                 // পথের দৈর্ঘ্য: বাছাই করা বনাম সব বিন

WebServer server(80);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ---- অন্য ট্যাবের ফাংশন ----
void rankBins(); void planRoute(); void webBegin(); void drawList();

float jsonNum(const String &j, const char *key) {   // {"key":12.5,...} থেকে সংখ্যা
  int i = j.indexOf(String("\"") + key + "\":");
  if (i < 0) return NAN;
  i += strlen(key) + 3;
  if (j.startsWith("null", i)) return NAN;
  return j.substring(i).toFloat();
}

void simBin(int k) {                        // নকল বিন: সময়ের সঙ্গে ধীরে ভরে
  BinData &d = data[k];
  d.fill = (millis() / 20000 + 30 * k) % 100;      // ২০ s-এ ১%
  d.score = d.fill; d.state = d.fill >= 85 ? 2 : d.fill >= 60 ? 1 : 0;
  d.hrs = (100 - d.fill) / 180.0;                  // ঘণ্টায় ১৮০%
  d.online = true; d.seenAt = millis(); d.fails = 0;
}

void pollBin(int k) {                       // একটি বিন থেকে /api/status
  BinData &d = data[k];
  if (strncmp(BINS[k].name, "sim", 3) == 0) { simBin(k); return; }
  if (d.ip == IPAddress()) d.ip = MDNS.queryHost(BINS[k].name, 2000);   // binN.local
  bool ok = false;
  if (d.ip != IPAddress()) {
    HTTPClient http;
    http.setTimeout(1500);
    if (http.begin("http://" + d.ip.toString() + "/api/status")) {
      if (http.GET() == 200) {
        String j = http.getString();
        d.score = jsonNum(j, "score"); d.state = jsonNum(j, "state");
        d.fill = isnan(jsonNum(j, "fill")) ? -1 : jsonNum(j, "fill");
        d.hrs = jsonNum(j, "hrs");
        ok = true;
      }
      http.end();
    }
  }
  if (ok) { d.online = true; d.seenAt = millis(); d.fails = 0; }
  else if (++d.fails >= 3) { d.online = false; d.ip = IPAddress(); }  // আবার খুঁজবে
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  for (int k = 0; k < N_BINS; k++)
    data[k] = {false, 0, 0, -1, NAN, IPAddress(), 0, 0};
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);   // সংগ্রাহকের Wi-Fi লাগবেই
  MDNS.begin("collector");
  webBegin();
  Serial.printf("সংগ্রাহক: http://collector.local · %s\n",
                WiFi.localIP().toString().c_str());
}

void loop() {
  static unsigned long tPoll = 0;
  static bool first = true;
  server.handleClient();
  if (first || millis() - tPoll >= POLL_MS) {
    first = false; tPoll = millis();
    for (int k = 0; k < N_BINS; k++) { pollBin(k); server.handleClient(); }
    rankBins(); planRoute(); drawList();
  }
}
