// অধ্যায় ৩৪ – ESP32-এর নিজের ওয়েবপাতা: সেন্সরের মান দেখা আর LED চালু-বন্ধ
// সংযোগ: DHT11 → GPIO 4 · LDR AO → GPIO 34 · লাল LED GPIO 25 (২২০ Ω) · Serial: 115200
// USE_AP = false: বাড়ি/স্কুলের Wi-Fi-তে যুক্ত হয় (secrets.h) · true: নিজেই Wi-Fi বানায়
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DHT.h>
#include "secrets.h"
const bool USE_AP = false;
const char *AP_NAME = "IoT-Lab-01", *AP_PASS = "esp32-lab-01";   // পাসওয়ার্ড অন্তত ৮ অক্ষর
const int LDR_PIN = 34, LED_PIN = 25;
WebServer server(80);                            // ওয়েবের সাধারণ দরজা: ৮০
DHT dht(4, DHT11);
float tempC = NAN, hum = NAN;
bool ledOn = false;

String page() {                                  // উত্তর হিসেবে পাঠানো HTML
  int light = 100 - analogRead(LDR_PIN) * 100 / 4095;
  String s = "<!DOCTYPE html><html><head><meta charset='utf-8'>";
  s += "<meta name='viewport' content='width=device-width'>";
  s += "<meta http-equiv='refresh' content='5'><title>IoT ল্যাব</title><style>"
       "body{font-family:sans-serif;text-align:center} b{font-size:2em}"
       "a{display:inline-block;margin:8px;padding:12px 24px;background:#0d9488;"
       "color:#fff;border-radius:8px;text-decoration:none}</style></head><body>"
       "<h2>আমার ESP32</h2>";
  s += "<p>তাপমাত্রা<br><b>" + String(tempC, 1) + " °C</b></p>";
  s += "<p>আর্দ্রতা<br><b>" + String(hum, 0) + " %</b></p>";
  s += "<p>আলো<br><b>" + String(light) + " %</b></p>";
  s += "<p>LED: " + String(ledOn ? "জ্বলছে" : "নেভানো") + "</p>";
  s += "<a href='/on'>জ্বালাও</a><a href='/off'>নেভাও</a>";
  s += "<p><small>প্রতি ৫ সেকেন্ডে নিজে হালনাগাদ</small></p></body></html>";
  return s;
}
void goHome() { server.sendHeader("Location", "/"); server.send(303); }   // আবার মূল পাতায়
void handleRoot() { server.send(200, "text/html; charset=utf-8", page()); }
void handleOn()   { ledOn = true;  digitalWrite(LED_PIN, HIGH); goHome(); }
void handleOff()  { ledOn = false; digitalWrite(LED_PIN, LOW);  goHome(); }
void handleNotFound() { server.send(404, "text/plain; charset=utf-8", "এই পাতা নেই"); }

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();
  if (USE_AP) {
    WiFi.softAP(AP_NAME, AP_PASS);               // নিজেই একটি Wi-Fi (রাউটার ছাড়া)
    Serial.printf("\n\"%s\"-এ যুক্ত হও, তারপর খোলো http://%s\n", AP_NAME,
                  WiFi.softAPIP().toString().c_str());
  } else {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    unsigned long t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(250);
    Serial.printf("\nখোলো http://%s  (বা http://iotlab.local)\n",
                  WiFi.localIP().toString().c_str());
    MDNS.begin("iotlab");                        // নাম দিয়ে খোঁজা: iotlab.local
  }
  server.on("/", handleRoot);                    // কোন ঠিকানায় কোন ফাংশন
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.onNotFound(handleNotFound);
  server.begin();
}

void loop() {
  server.handleClient();                         // কেউ পাতা চাইলে উত্তর দাও
  static unsigned long tDht = 0;
  if (millis() - tDht >= 2000) {
    tDht = millis();
    float t = dht.readTemperature(), h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) { tempC = t; hum = h; }
  }
}
