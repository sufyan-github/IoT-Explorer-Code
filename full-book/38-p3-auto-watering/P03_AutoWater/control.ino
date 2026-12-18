// P3 – control.ino: সেচের স্টেট মেশিন, পাম্প আর সুরক্ষা

void logEvent(const char *what) {          // প্রতিটি ঘটনার এক সারি CSV
  Serial.printf("%lu,%s,%d,%d,%.0f\n", millis(), what, soilPct, doses, mlToday);
}

void pumpSet(bool on) {
  digitalWrite(RELAY_PIN, on == RELAY_ACTIVE_HIGH ? HIGH : LOW);
  if (on && !pumpIsOn) pumpSince = millis();
  if (!on && pumpIsOn) mlToday += flowMlPerS * (millis() - pumpSince) / 1000.0;
  pumpIsOn = on;
}

void goTo(State s) {
  pumpSet(s == DOSING);                    // শুধু DOSING-এ পাম্প চলে, আর কোথাও নয়
  state = s;
  tState = millis();
  const char *names[] = {"idle", "dosing", "soaking", "paused", "fault"};
  logEvent(names[s]);
}

void raiseFault(Fault f) {
  fault = f;
  goTo(FAULT);
}

void faultBeep() {                         // সমস্যায়: প্রতি ১০ s-এ দুটি ছোট বিপ
  unsigned long t = (millis() - tState) % 10000;
  digitalWrite(BUZZER_PIN, t < 150 || (t > 300 && t < 450));
}

void control() {
  static unsigned long tCheck = 0;
  if (pumpIsOn && millis() - pumpSince > PUMP_MAX_MS)   // শেষ পাহারা
    raiseFault(PUMP_TOO_LONG);

  switch (state) {
    case IDLE:                             // মিনিটে একবার মাপো, শুকনো হলে চক্র শুরু
      if (due(tCheck, 60000)) {
        if (!readSoil()) { raiseFault(SENSOR); break; }
        if (soilPct < START_BELOW) { cycleStartPct = soilPct; doses = 0; goTo(DOSING); }
      }
      break;

    case DOSING:                           // নির্দিষ্ট সময় পাম্প, তারপর অপেক্ষা
      if (millis() - tState >= DOSE_MS) { doses++; goTo(SOAKING); }
      break;

    case SOAKING:                          // পানি ছড়াক, তারপর আবার মাপো
      if (millis() - tState < SOAK_MS) break;
      if (!readSoil())                     { raiseFault(SENSOR); break; }
      if (soilPct >= STOP_AT)              { goTo(IDLE); break; }  // কাজ শেষ
      if (mlToday >= DAY_LIMIT_ML)         { raiseFault(DAY_LIMIT); break; }
      if (doses >= NO_RISE_DOSES && soilPct - cycleStartPct < NO_RISE_PCT) {
        raiseFault(NO_RISE); break;        // পানি যাচ্ছে না: ট্যাংক খালি? নল খোলা?
      }
      if (doses >= MAX_DOSES)              { goTo(IDLE); break; }  // এ চক্রে আর নয়
      goTo(DOSING);                        // আরেক দফা
      break;

    case PAUSED:                           // হাতে বন্ধ: কিছুই করে না
      break;

    case FAULT:                            // মানুষ না দেখা পর্যন্ত পাম্প বন্ধ
      faultBeep();
      break;
  }
  if (state != FAULT) digitalWrite(BUZZER_PIN, LOW);
}
