// অধ্যায় ৩৫ – ক্লাউডের সঙ্গে দুই দিকে কথা: ThingSpeak-এ মাপ পাঠানো, আর সেখান থেকে আদেশ আনা
// সংযোগ: DHT11 → GPIO 4 · LDR AO → GPIO 34 · লাল LED GPIO 25 (২২০ Ω) · Serial: 115200
// secrets.h-এ Wi-Fi আর ThingSpeak-এর চাবি (৩৫.৭-এর ধাপ দেখো)
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <DHT.h>
#include "secrets.h"
const int LDR_PIN = 34, LED_PIN = 25;
const unsigned long SEND_MS = 20000;            // বিনামূল্যের নিয়মে ১৫ s-এর বেশি ফাঁক রাখি
const unsigned long CMD_MS = 10000;             // আদেশ দেখা: প্রতি ১০ s
DHT dht(4, DHT11);
WiFiClientSecure tls;                           // HTTPS: পথে তথ্য গোপন থাকে
int sent = 0, failed = 0;

String httpGet(const String &url, int &code) {  // একটি GET অনুরোধ, উত্তর লেখা হিসেবে
  HTTPClient http;
  http.setTimeout(8000);
  if (!http.begin(tls, url)) { code = -1; return ""; }
  code = http.GET();
  String body = (code > 0) ? http.getString() : "";
  http.end();
  return body;
}

void sendReadings() {
  float t = dht.readTemperature(), h = dht.readHumidity();
  int light = 100 - analogRead(LDR_PIN) * 100 / 4095;
  if (isnan(t) || isnan(h)) { Serial.println("DHT সাড়া দেয়নি, এবার পাঠালাম না"); return; }
  String url = "https://api.thingspeak.com/update?api_key=" + String(TS_DATA_WRITE_KEY) +
               "&field1=" + String(t, 1) + "&field2=" + String(h, 0) +
               "&field3=" + String(light);
  int code;
  String body = httpGet(url, code);
  long entry = body.toInt();                    // সফল হলে এন্ট্রি নম্বর, ব্যর্থ হলে ০
  if (code == 200 && entry > 0) { sent++; Serial.printf("পাঠানো হলো #%ld ", entry);
    Serial.printf("(%.1f °C, %.0f%%, আলো %d%%)\n", t, h, light); }
  else { failed++; Serial.printf("ব্যর্থ: HTTP %d, উত্তর \"%s\"\n", code, body.c_str()); }
}

void checkCommand() {                           // চ্যানেল ২-এর field1-এর শেষ মান: "1" = জ্বালাও
  String url = "https://api.thingspeak.com/channels/" + String(TS_CMD_CHANNEL) +
               "/fields/1/last.txt?api_key=" + String(TS_CMD_READ_KEY);
  int code;
  String body = httpGet(url, code);
  body.trim();
  if (code != 200) { Serial.printf("আদেশ আনা গেল না (HTTP %d)\n", code); return; }
  bool want = (body == "1");
  if (want != (bool)digitalRead(LED_PIN)) {
    digitalWrite(LED_PIN, want);
    Serial.printf("ক্লাউডের আদেশ: LED %s\n", want ? "জ্বালাও" : "নেভাও");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();
  tls.setInsecure();                            // শেখার জন্য: সার্ভারের পরিচয় যাচাই করে না (৩৫.৮)
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Wi-Fi");
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(250);
  Serial.println(WiFi.status() == WL_CONNECTED ? " যুক্ত" : " ব্যর্থ");
}

void loop() {
  static unsigned long tSend = 0, tCmd = 0;
  if (WiFi.status() != WL_CONNECTED) return;    // সংযোগ নেই: অপেক্ষা (নিজে থেকে আবার যুক্ত হবে)
  if (millis() - tSend >= SEND_MS || tSend == 0) { tSend = millis(); sendReadings(); }
  if (millis() - tCmd >= CMD_MS) { tCmd = millis(); checkCommand(); }
}
