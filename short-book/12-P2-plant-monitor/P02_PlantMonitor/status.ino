// P2 – status.ino: গাছের সবচেয়ে জরুরি সমস্যা বাছা, RGB রং আর বাজার

Problem evaluate() {  // ওপরের প্রশ্ন আগে: সবচেয়ে জরুরিটি জেতে
  const Plant &p = PLANTS[plantIdx];
  if (soilPct >= 0 && soilPct < p.waterAt) return DRY;
  if (soilPct > p.tooWet)                  return WET;
  if (!isnan(tempC) && tempC > p.tMax)     return HOT;
  if (!isnan(tempC) && tempC < p.tMin)     return COLD;
  if (sunToday > p.sunMax)                 return SUNNY;  // আজকের হিসাব, সঙ্গে সঙ্গে
  if (sunYesterday >= 0 && sunYesterday < p.sunMin) return DIM;  // পুরো গতকালের হিসাব
  return FINE;
}

void setColor(int r, int g, int b) {               // অধ্যায় ১৩: কমন-ক্যাথোড RGB
  analogWrite(R_PIN, r); analogWrite(G_PIN, g); analogWrite(B_PIN, b);
}

void showColor() {
  bool blinkOn = (millis() / 500) % 2;  // সমস্যা হলে আধা সেকেন্ড পরপর জ্বলা-নেভা
  switch (problem) {
    case FINE:  setColor(0, 40, 0); return;        // মৃদু সবুজ, স্থির: সব ঠিক
    case DRY:   blinkOn ? setColor(255, 0, 0)   : setColor(0, 0, 0); return;  // লাল
    case WET:   blinkOn ? setColor(0, 0, 255)   : setColor(0, 0, 0); return;  // নীল
    case HOT:
    case COLD:  blinkOn ? setColor(255, 120, 0) : setColor(0, 0, 0); return;  // কমলা
    case DIM:
    case SUNNY: blinkOn ? setColor(160, 0, 255) : setColor(0, 0, 0); return;  // বেগুনি
  }
}

void buzzerUpdate() {  // শুধু "পানি দাও"-তে, তিন বিপ, ৩০ মিনিটে একবার
  static unsigned long lastAlarm = 0, tStart = 0;
  static bool beeping = false;
  const unsigned long REPEAT = 30UL * 60 * 1000;
  bool night = QUIET_AT_NIGHT && lightPct < NIGHT_PCT;
  bool waited = lastAlarm == 0 || millis() - lastAlarm >= REPEAT;
  if (!beeping && problem == DRY && !night && waited) {
    beeping = true; tStart = millis(); lastAlarm = millis();
  }
  if (beeping) {
    unsigned long t = millis() - tStart;  // ০–১০০০ ms: বিপ-চুপ-বিপ-চুপ-বিপ
    digitalWrite(BUZZER_PIN, (t / 200) % 2 == 0);
    if (t >= 1000) { beeping = false; digitalWrite(BUZZER_PIN, LOW); }
  }
}
