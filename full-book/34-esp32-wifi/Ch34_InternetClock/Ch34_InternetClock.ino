// অধ্যায় ৩৪ – ইন্টারনেট থেকে সঠিক সময় (NTP), আর সময়-ছাপসহ তাপমাত্রার CSV
// সংযোগ: DHT11 DATA → GPIO 4 (VCC 3V3) · Serial: 115200 · secrets.h-এ Wi-Fi
#include <WiFi.h>
#include <DHT.h>
#include "secrets.h"
#include "time.h"
const char *TZ_BD = "BDT-6";                     // বাংলাদেশ: UTC+6 (চিহ্ন উল্টো লেখা হয়)
const char *NTP1 = "bd.pool.ntp.org", *NTP2 = "pool.ntp.org";
DHT dht(4, DHT11);

bool waitForTime(unsigned long ms) {             // সময় এসেছে কি? (২০২৩-এর পরের তারিখ মানে হ্যাঁ)
  unsigned long t0 = millis();
  while (millis() - t0 < ms) {
    if (time(nullptr) > 1700000000) return true;
    delay(200);
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Wi-Fi");
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(250);
  Serial.println(WiFi.status() == WL_CONNECTED ? " যুক্ত" : " ব্যর্থ: সময় আনা যাবে না");

  configTzTime(TZ_BD, NTP1, NTP2);               // NTP চালু, এরপর নিজে থেকেই মাঝে মাঝে মেলায়
  if (waitForTime(10000)) Serial.println("সময় মিলেছে");
  else Serial.println("সময় পাওয়া যায়নি (ইন্টারনেট আছে তো?)");
  Serial.println("datetime,temp_C,hum_pct");     // CSV শিরোনাম (অধ্যায় ৩৩)
}

void loop() {
  static unsigned long tLog = 0;
  if (millis() - tLog < 5000) return;            // প্রতি ৫ সেকেন্ডে এক সারি
  tLog = millis();
  struct tm now;
  char stamp[24] = "unknown";
  if (getLocalTime(&now, 100)) strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", &now);
  float t = dht.readTemperature(), h = dht.readHumidity();
  Serial.printf("%s,%.1f,%.0f\n", stamp, t, h);
}
