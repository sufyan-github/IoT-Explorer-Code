// P15 – cloud.ino: ThingSpeak-এ পাঠানো (অধ্যায় ৩৫); না পারলেও স্থানীয় সতর্কতা চলে

bool sendCloud() {
  digitalWrite(BUZZER_PIN, LOW);         // পাঠানোর সময় বাজার আটকে না থাকুক
  WiFiClientSecure tls;
  tls.setInsecure();                          // শেখার জন্য (অধ্যায় ৩৫.৮)
  HTTPClient http;
  http.setTimeout(5000);                      // বেশিক্ষণ আটকে থাকা নয়
  String url = "https://api.thingspeak.com/update?api_key=" + String(TS_WRITE_KEY)
             + "&field1=" + String(levelCm, 1) + "&field2=" + String(rateCmH, 1)
             + "&field3=" + String((int)state) + "&field4=" + String(tempC, 0)
             + "&field5=" + String(WiFi.RSSI());
  bool ok = false;
  if (http.begin(tls, url)) {
    ok = http.GET() == 200 && http.getString().toInt() > 0;   // ০ = লেখা হয়নি
    http.end();
  }
  return ok;
}
