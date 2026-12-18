// অধ্যায় ৫৫ · পরীক্ষণ ১০ – Wi-Fi সংকেতের শক্তি (RSSI, dBm) বনাম দূরত্ব
// সংযোগ: শুধু USB (পাওয়ার-ব্যাংকে চালালে হাঁটা যায়) · secrets.h-এ Wi-Fi
#include <WiFi.h>
#include "secrets.h"

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  pinMode(2, OUTPUT);                         // বোর্ডের নীল LED: সংযুক্ত
  digitalWrite(2, HIGH);
  Serial.println("rssi_avg_dBm");
}

void loop() {
  long s = 0;
  for (int i = 0; i < 10; i++) { s += WiFi.RSSI(); delay(100); }   // ১ s-এর গড়
  Serial.printf("%ld\n", s / 10);
}
