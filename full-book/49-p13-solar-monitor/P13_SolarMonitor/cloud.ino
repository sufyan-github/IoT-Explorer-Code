// P13 – cloud.ino: অল্প সময়ের জন্য Wi-Fi, একবার পাঠানো, আবার Wi-Fi বন্ধ (অধ্যায় ৩৫)

bool sendCloud(float t, float h, float light, float vb, float vp) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) delay(100);
  bool ok = false;
  if (WiFi.status() == WL_CONNECTED) {    // ১০ s-এ না হলে চেষ্টা বাদ: শক্তি বাঁচাও
    WiFiClientSecure tls;
    tls.setInsecure();                        // শেখার জন্য (অধ্যায় ৩৫.৮)
    HTTPClient http;
    http.setTimeout(8000);
    String url = "https://api.thingspeak.com/update?api_key=" + String(TS_WRITE_KEY)
               + "&field1=" + String(t, 1) + "&field2=" + String(h, 0)
               + "&field3=" + String(light, 0) + "&field4=" + String(vb, 2)
               + "&field5=" + String(vp, 2) + "&field6=" + String(bootCount)
               + "&field7=" + String(level) + "&field8=" + String(minBatt, 2);
    if (http.begin(tls, url)) {
      int code = http.GET();
      ok = code == 200 && http.getString().toInt() > 0;   // ০ মানে লেখা হয়নি
      http.end();
    }
  }
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);                        // ঘুমের আগে রেডিও পুরো বন্ধ
  return ok;
}
