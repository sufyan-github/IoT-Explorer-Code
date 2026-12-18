// P18 – decide.ino: সকালে একবার সিদ্ধান্ত
//                   তারপর পাম্প ধাপে ধাপে: পানি দাও → শুষতে দাও

static float targetMl = 0;                  // আজ মোট কত দেব
static bool pumping = false, soaking = false;
static unsigned long phaseAt = 0, pulseMs = 0;   // এই ধাপ কত লম্বা
static int soilStart = 0;                   // শুরুতে মাটি কত % ছিল

void startWatering(float ml) {
  targetMl = min(givenMl + ml, (float)MAX_ML);   // দিনে MAX_ML-এর বেশি নয়
  soilStart = soilPct;
  pumping = false; soaking = true;
  phaseAt = millis() - SOAK_MS;             // অপেক্ষা ছাড়াই প্রথম ধাপ
  decision = D_WATER;
  digitalWrite(BUZZER_PIN, HIGH); delay(60); digitalWrite(BUZZER_PIN, LOW);
  Serial.printf("পানি শুরু: লক্ষ্য %.0f মিলি\n", targetMl);
}

void decide() {
  if (decision != D_WAIT || hourNow() != WATER_HOUR) return;  // দিনে একবার
  if (soilPct < 0) { decision = D_FAULT; return; }
  // ১. চাহিদা: গতকালের তাপ থেকে; না পেলে আজকের; তাও না পেলে ৪ মিমি
  int doy = dayOfYear();
  float et0 = et0Mm(yMin, yMax, doy);
  if (isnan(et0)) et0 = et0Mm(tMin, tMax, doy);
  if (isnan(et0)) et0 = 4;
  needMl = potMl(KC * et0);
  // ২. বাদ দেওয়ার কারণ, অগ্রাধিকারের ক্রমে
  bool rainedLately = lastRainMs && millis() - lastRainMs < 6UL * 3600000;
  bool fcRain = !isnan(fcMm) && (fcMm >= SKIP_MM || fcProb >= SKIP_PROB);
  Decision d = D_WATER;
  if (rainNow || rainedLately) d = D_SKIP_RAIN;
  else if (soilPct >= SOIL_WET) d = D_SKIP_WET;
  else if (fcRain) d = D_SKIP_FCAST;
  Serial.printf("ET0 %.1f মিমি · চাহিদা %.0f মিলি · মাটি %d%% → %d\n",
                et0, needMl, soilPct, d);
  if (d != D_WATER) {                       // আজ বাদ: পুরো বাঁধা পরিমাণ বাঁচল
    decision = d; savedMl += FIXED_ML; return;
  }
  float ml = soilPct <= SOIL_DRY ? needMl * 1.2 : needMl;   // খুব শুকনো
  savedMl += max(0.0f, FIXED_ML - ml);
  startWatering(ml);
}

void pumpTask() {                           // ধাপে পানি → SOAK_MS অপেক্ষা
  if (decision != D_WATER) { digitalWrite(RELAY_PIN, LOW); return; }
  unsigned long now = millis();
  if (pumping && now - phaseAt >= pulseMs) {
    digitalWrite(RELAY_PIN, LOW);
    pumping = false; soaking = true; phaseAt = now;
    givenMl += flowMlS * pulseMs / 1000.0;  // সময় × প্রবাহ = পানি
  } else if (soaking && now - phaseAt >= SOAK_MS) {
    soaking = false;
    if (givenMl >= targetMl || soilPct >= SOIL_WET) {   // লক্ষ্য পূরণ / ভেজা
      bool noRise = givenMl >= 200 && soilPct - soilStart < 3;
      decision = noRise ? D_FAULT : D_DONE; // এত পানিতেও মাটি বদলাল না?
      Serial.printf("শেষ: %.0f মিলি, মাটি %d%% → %s\n", givenMl, soilPct,
                    noRise ? "সমস্যা" : "ঠিক");
      return;
    }
    float leftMs = (targetMl - givenMl) / flowMlS * 1000;   // বাকি পানির সময়
    pulseMs = min((float)PULSE_MS, max(leftMs, 500.0f)); // শেষ ধাপ ছোট
    pumping = true; phaseAt = now;
    digitalWrite(RELAY_PIN, HIGH);          // কিটের রিলে: HIGH = চালু
  }
}
