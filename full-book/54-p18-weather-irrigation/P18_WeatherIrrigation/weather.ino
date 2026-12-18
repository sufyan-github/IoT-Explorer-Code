// P18 – weather.ino: FAO-56 হারগ্রিভস সূত্রে চাহিদা
//                    Open-Meteo থেকে আজকের বৃষ্টির পূর্বাভাস

float raMm(int doy) {                       // বায়ুমণ্ডলের মাথায় সূর্যের শক্তি
  float phi = LAT * PI / 180;               // অক্ষাংশ, রেডিয়ানে
  float dr = 1 + 0.033 * cos(2 * PI * doy / 365);     // সূর্য থেকে দূরত্ব
  float dec = 0.409 * sin(2 * PI * doy / 365 - 1.39); // সূর্যের হেলান
  float ws = acos(-tan(phi) * tan(dec));    // সূর্যাস্তের কোণ
  float ra = 24 * 60 / PI * 0.0820 * dr
           * (ws * sin(phi) * sin(dec) + cos(phi) * cos(dec) * sin(ws));
  return ra * 0.408;                        // MJ/m²/দিন → মিমি/দিন
}

float et0Mm(float lo, float hi, int doy) {  // হারগ্রিভস, মিমি/দিন
  if (isnan(lo) || isnan(hi) || hi <= lo || doy < 1) return NAN;
  return 0.0023 * ((lo + hi) / 2 + 17.8) * sqrt(hi - lo) * raMm(doy);
}

float potMl(float mm) {                     // মিমি × টবের মুখ = মিলি
  float areaCm2 = PI * (POT_CM / 2) * (POT_CM / 2);
  return mm * areaCm2 / 10;                 // ১ মিমি × ১ বর্গসেমি = ০.১ মিলি
}

float jsonFirst(const String &j, const char *key) {   // "key":[3.2] → 3.2
  int i = j.indexOf(String("\"") + key + "\":[");
  if (i < 0) return NAN;
  i += strlen(key) + 4;
  if (j.startsWith("null", i)) return NAN;
  return j.substring(i).toFloat();
}

bool fetchForecast() {                      // ব্যর্থ হলে আগের মান থাকে
  String url = "https://api.open-meteo.com/v1/forecast?latitude="
             + String(LAT, 2) + "&longitude=" + String(LON, 2)
             + "&daily=precipitation_sum,precipitation_probability_max"
             + "&timezone=auto&forecast_days=1";
  WiFiClientSecure tls;
  tls.setInsecure();                        // শেখার জন্য (অধ্যায় ৩৫)
  HTTPClient http;
  http.setTimeout(5000);
  bool ok = false;
  if (http.begin(tls, url)) {
    if (http.GET() == 200) {
      String j = http.getString();
      float mm = jsonFirst(j, "precipitation_sum");
      float p = jsonFirst(j, "precipitation_probability_max");
      if (!isnan(mm)) { fcMm = mm; fcProb = isnan(p) ? 0 : p; ok = true; }
    }
    http.end();
  }
  Serial.printf("পূর্বাভাস %s: আজ %.1f মিমি, %.0f%%\n",
                ok ? "পেলাম" : "পাইনি", fcMm, fcProb);
  return ok;
}
