// অধ্যায় ৬ – আশপাশের Wi-Fi নেটওয়ার্ক খোঁজা (কোনো পাসওয়ার্ড লাগে না)
// বোর্ড: "ESP32 Dev Module" · Serial Monitor: 115200 baud
#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);          // স্টেশন মোড: সাধারণ ডিভাইসের মতো আচরণ
  WiFi.disconnect();            // আগের কোনো সংযোগ থাকলে বিচ্ছিন্ন
  delay(100);
  Serial.print("এই বোর্ডের MAC ঠিকানা: ");
  Serial.println(WiFi.macAddress());
}

void loop() {
  Serial.println("নেটওয়ার্ক খোঁজা হচ্ছে...");
  int n = WiFi.scanNetworks();  // আশপাশের নেটওয়ার্কের সংখ্যা
  for (int i = 0; i < n; i++) {
    Serial.print(i + 1);
    Serial.print(". ");
    Serial.print(WiFi.SSID(i));         // নেটওয়ার্কের নাম
    Serial.print("  সংকেত: ");
    Serial.print(WiFi.RSSI(i));         // dBm-এ সংকেতের শক্তি
    Serial.print(" dBm  চ্যানেল: ");
    Serial.println(WiFi.channel(i));
  }
  WiFi.scanDelete();            // ফলাফল মুছে মেমরি খালি করো
  delay(10000);                 // ১০ সেকেন্ড পর আবার
}
