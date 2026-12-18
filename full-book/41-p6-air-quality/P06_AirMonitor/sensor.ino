// P6 – sensor.ino: গ্যাস-সেন্সরের রোধ, DHT11, আর পরিষ্কার বাতাসের ভিত্তি

float sensorVolts() {                // ৩২ বার গড়, বিভাজক ফিরিয়ে আসল AO (অধ্যায় ১৮)
  long mv = 0;
  for (int i = 0; i < 32; i++) mv += analogReadMilliVolts(GAS_PIN);
  return (mv / 32.0) / 1000.0 * DIVIDER;
}

float readRsFactor() {                     // Rs ÷ RL = (VC − V) ÷ V
  float v = max(sensorVolts(), 0.05f);
  return (VC - v) / v;
}

void readDht() {
  float t = dht.readTemperature(), h = dht.readHumidity();
  if (isnan(t) || isnan(h) || t < 0 || t > 50 || h < 5 || h > 95) return;
  tempC = t; hum = h;
}

void captureBaseline() {                   // ১০ সেকেন্ডের গড়, স্থায়ী মেমোরিতে রাখা
  readDht();                               // ভিত্তির সঙ্গে তখনকার তাপ-আর্দ্রতাও
  float sum = 0;
  for (int i = 0; i < 10; i++) { sum += readRsFactor(); delay(1000); }
  r0Factor = sum / 10;
  baseT = tempC; baseH = hum;
  prefs.putFloat("r0", r0Factor);
  prefs.putFloat("t", baseT); prefs.putFloat("h", baseH);
  ratio = 1; level = 0; savedAt = millis(); baseSince = millis();
  Serial.printf("নতুন ভিত্তি: R0 গুণক %.3f (%.1f C, %.0f%%)\n", r0Factor, baseT, hum);
}

void autoBaseline() {                      // প্রতি সেকেন্ডে ডাকা হয়
  static unsigned long cleanerSince = 0;
  if (ratio > 1.05) {                      // ভিত্তির চেয়েও পরিষ্কার?
    if (cleanerSince == 0) cleanerSince = millis();
    if (millis() - cleanerSince > 600000) {   // টানা ১০ মিনিট: ভিত্তি ওপরে
      r0Factor *= ratio;                   // এখনকার বাতাসকে নতুন "১"
      prefs.putFloat("r0", r0Factor);
      ratio = 1; cleanerSince = 0; baseSince = millis();
      Serial.println("ভিত্তি নিজে থেকে আরও পরিষ্কার বাতাসে সরল");
    }
  } else cleanerSince = 0;                 // খারাপের দিকে ভিত্তি কখনো নিজে নামে না
}
