// P18 – clock.ino: নেট থাকলে NTP থেকে সময়
// নেট না থাকলে Serial-এ লেখো: t2026-11-15 05:58

static long manualBase = -1;                // হাতে বসানো মুহূর্ত (সেকেন্ড)
static unsigned long manualAt = 0;          // কখন বসানো হলো (millis)

void clockBegin() {
  configTime(6 * 3600, 0, "pool.ntp.org", "time.google.com");   // UTC+৬
}

bool nowTm(struct tm &t) {                  // এখনকার সময়, যেভাবে পাই
  if (getLocalTime(&t, 10)) return true;    // NTP থেকে
  if (manualBase < 0) return false;
  time_t s = manualBase + (millis() - manualAt) / 1000;
  localtime_r(&s, &t);                      // হাতে বসানো ভিত্তি থেকে গুনে
  return true;
}

int hourNow() { struct tm t; return nowTm(t) ? t.tm_hour : -1; }
int dayOfYear() { struct tm t; return nowTm(t) ? t.tm_yday + 1 : -1; }

void serialClock() {                        // t2026-11-15 05:58
  if (!Serial.available() || Serial.peek() != 't') return;
  String s = Serial.readStringUntil('\n');
  struct tm t = {};
  int n = sscanf(s.c_str(), "t%d-%d-%d %d:%d", &t.tm_year, &t.tm_mon,
                 &t.tm_mday, &t.tm_hour, &t.tm_min);
  if (n != 5) return;
  t.tm_year -= 1900; t.tm_mon -= 1;
  manualBase = mktime(&t);                  // mktime আর localtime একই নিয়মে
  manualAt = millis();
  Serial.printf("সময় বসল: বছরের দিন %d, %02d:%02d\n",
                dayOfYear(), t.tm_hour, t.tm_min);
}

void dailyRoll() {                          // মধ্যরাতে: আজ → গতকাল, নতুন দিন
  static int lastDay = -1;
  int d = dayOfYear();
  if (d < 0) return;
  if (lastDay >= 0 && d != lastDay) {
    if (tMax > tMin) { yMin = tMin; yMax = tMax; }
    tMin = 99; tMax = -99; givenMl = 0;
    decision = D_WAIT;
    prefs.putFloat("saved", savedMl);       // বিদ্যুৎ গেলেও হিসাব থাকে
  }
  lastDay = d;
}
