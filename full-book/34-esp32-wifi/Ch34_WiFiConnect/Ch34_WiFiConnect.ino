// অধ্যায় ৩৪ – Wi-Fi-তে যুক্ত হওয়া: সময়সীমা, অবস্থা, ঘটনা আর নিজে থেকে আবার যুক্ত হওয়া
// সংযোগ: কোনো তার লাগবে না (বোর্ডের নীল LED GPIO 2) · Serial: 115200
// secrets.h-এ নিজের Wi-Fi-এর নাম আর পাসওয়ার্ড লেখো
#include <WiFi.h>
#include "secrets.h"
const int LED_PIN = 2;
const unsigned long TIMEOUT_MS = 15000;          // ১৫ সেকেন্ডে না হলে হাল ছাড়ি

const char *statusText(wl_status_t s) {          // অবস্থার সংখ্যা → বাংলা কথা
  switch (s) {
    case WL_CONNECTED:       return "যুক্ত";
    case WL_NO_SSID_AVAIL:   return "এই নামের নেটওয়ার্ক পাওয়া যায়নি";
    case WL_CONNECT_FAILED:  return "যুক্ত হতে ব্যর্থ (পাসওয়ার্ড?)";
    case WL_CONNECTION_LOST: return "সংযোগ হারিয়েছে";
    case WL_DISCONNECTED:    return "বিচ্ছিন্ন";
    default:                 return "অপেক্ষায়";
  }
}

void onWiFiEvent(WiFiEvent_t event, WiFiEventInfo_t info) {   // চিপ নিজে খবর দেয়
  if (event == ARDUINO_EVENT_WIFI_STA_GOT_IP)
    Serial.printf("[ঘটনা] ঠিকানা পেলাম: %s\n", WiFi.localIP().toString().c_str());
  if (event == ARDUINO_EVENT_WIFI_STA_DISCONNECTED)
    Serial.printf("[ঘটনা] বিচ্ছিন্ন, কারণ %d (%s)\n", info.wifi_sta_disconnected.reason,
      WiFi.disconnectReasonName((wifi_err_reason_t)info.wifi_sta_disconnected.reason));
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.mode(WIFI_STA);                            // স্টেশন: রাউটারের সঙ্গে যুক্ত হব
  WiFi.onEvent(onWiFiEvent);
  WiFi.setAutoReconnect(true);                    // হারালে নিজে থেকে আবার চেষ্টা
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.printf("\n\"%s\"-এ যুক্ত হচ্ছি", WIFI_SSID);

  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < TIMEOUT_MS) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN)); // অপেক্ষার সময় মিটমিট
    Serial.print(".");
    delay(250);
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("IP ঠিকানা : %s\n", WiFi.localIP().toString().c_str());
    Serial.printf("রাউটার    : %s\n", WiFi.gatewayIP().toString().c_str());
    Serial.printf("DNS       : %s\n", WiFi.dnsIP().toString().c_str());
    Serial.printf("MAC       : %s\n", WiFi.macAddress().c_str());
    Serial.printf("চ্যানেল    : %d\n", WiFi.channel());
  } else {
    Serial.printf("পারলাম না: %s\n", statusText(WiFi.status()));
  }
}

void loop() {
  static unsigned long tPrint = 0;
  bool ok = WiFi.status() == WL_CONNECTED;
  digitalWrite(LED_PIN, ok ? HIGH : (millis() / 100) % 2);   // যুক্ত = স্থির, নইলে দ্রুত মিটমিট
  if (millis() - tPrint >= 5000) {
    tPrint = millis();
    if (ok) Serial.printf("সংকেত %d dBm · IP %s\n", WiFi.RSSI(),
                          WiFi.localIP().toString().c_str());
    else    Serial.printf("অবস্থা: %s\n", statusText(WiFi.status()));
  }
}
