// P2 – sensors.ino: মাটি, বাতাস আর আলো মাপা; VPD আর রোদের ঘণ্টার হিসাব

void readSoil() {  // শুধু মাপার ৫০ ms বিদ্যুৎ (অধ্যায় ১৭)
  digitalWrite(SOIL_PWR, HIGH);
  delay(50);
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogRead(SOIL_PIN);
  digitalWrite(SOIL_PWR, LOW);
  int pct = constrain(map(s / 16, dryRaw, wetRaw, 0, 100), 0, 100);
  if (soilPct >= 0 && pct - soilPct >= 15) {  // হঠাৎ ১৫%-এর বেশি বাড়া = কেউ পানি দিয়েছে
    waterings++;
    Serial.printf("পানি দেওয়া হলো (%d%% → %d%%), আজ %d বার\n", soilPct, pct, waterings);
  }
  soilPct = pct;
}

float vpd(float t, float rh) {  // বাষ্পচাপের ঘাটতি, kPa (FAO-৫৬-এর সূত্র)
  float es = 0.6108 * exp(17.27 * t / (t + 237.3));  // সম্পৃক্ত বাষ্পচাপ
  return es * (1 - rh / 100.0);
}

void readDht() {                                   // অধ্যায় ৩৩-এর যাচাই
  float t = dht.readTemperature(), h = dht.readHumidity();
  if (isnan(t) || isnan(h) || t < 0 || t > 50 || h < 5 || h > 95) return;
  tempC = t; hum = h;
  vpdKpa = vpd(t, h);
}

void readLight() {                                 // প্রতি সেকেন্ডে একবার ডাকা হয়
  static unsigned long darkSince = 0;
  static bool longNight = false;
  float pct = (analogRead(LDR_PIN) - LIGHT_DARK) * 100.0 / (LIGHT_BRIGHT - LIGHT_DARK);
  lightPct = 0.2 * constrain(pct, 0, 100) + 0.8 * lightPct;   // EMA (অধ্যায় ৩০)

  if (lightPct >= SUN_PCT) sunToday += 1.0 / 3600;  // রোদে থাকা প্রতিটি সেকেন্ড যোগ
  if (lightPct < NIGHT_PCT) {
    if (darkSince == 0) darkSince = millis();
    if (millis() - darkSince > 3UL * 3600 * 1000) longNight = true;  // টানা ৩ ঘণ্টা অন্ধকার
  } else {
    darkSince = 0;
    if (longNight) {  // লম্বা রাতের পর প্রথম আলো = নতুন দিন
      sunYesterday = sunToday;
      Serial.printf("নতুন দিন: গতকাল রোদ %.1f ঘণ্টা, পানি %d বার\n", sunYesterday, waterings);
      sunToday = 0; waterings = 0; longNight = false;
    }
  }
}
