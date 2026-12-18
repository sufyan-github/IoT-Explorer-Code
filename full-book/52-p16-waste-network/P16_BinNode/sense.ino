// P16 – sense.ino: ভরা % (মধ্যমা), গন্ধ (MQ-135), তাপ (DHT11), ব্যবহার গোনা (IR)

static unsigned long irSince = 0;           // IR কখন থেকে বাধা পাচ্ছে (০ = খোলা)

float readCm() {                            // একটি মাপ (অধ্যায় ১৯); উত্তর নেই = −১
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return us ? us * 0.0343 / 2 : -1;
}

bool measureFill() {                        // ৫ মাপের মধ্যমা → ভরা %
  if (irSince && millis() - irSince < 3000) return false;  // হাত ঢুকছে: পরে মাপো
  float v[5]; int n = 0;
  for (int i = 0; i < 5; i++) {
    float d = readCm();
    if (d > 2 && d < depthCm + 10) v[n++] = d;   // অসম্ভব মান বাদ
    delay(60);
  }
  if (n < 3) return false;
  for (int i = 1; i < n; i++)
    for (int j = i; j > 0 && v[j] < v[j - 1]; j--) {
      float t = v[j]; v[j] = v[j - 1]; v[j - 1] = t;
    }
  float f = (depthCm - v[n / 2]) / (depthCm - TOP_GAP) * 100;
  f = constrain(f, 0, 100);
  static int drops = 0;               // হঠাৎ ৩০-এর বেশি কম, পরপর দুবার = খালি করা
  if (!isnan(fillPct) && f < fillPct - 30) {
    if (++drops >= 2) { fillPct = f; drops = 0; markEmptied("নিজে বুঝল"); }
    return true;
  }
  drops = 0;
  fillPct = f;
  return true;
}

void readGas() {                            // Rs/R0: ১ = পরিষ্কার, কমলে গন্ধ বেশি
  long mv = 0;
  for (int i = 0; i < 32; i++) mv += analogReadMilliVolts(GAS_PIN);
  float v = max(mv / 32.0f / 1000.0f * DIVIDER, 0.05f);
  ratio = 0.8 * ratio + 0.2 * ((VC - v) / v / r0);   // ধীরে বদলানো গড়
}

void readDht() {                            // DHT11 মাপে ৫০ °C পর্যন্ত
  float t = dht.readTemperature();
  if (!isnan(t) && t > -5 && t < 60) tempC = t;
}

void countUse() {                           // বাধা ≥ ০.১ s, তারপর খোলা = একবার ফেলা
  bool blocked = digitalRead(IR_PIN) == LOW;
  unsigned long now = millis();
  if (blocked && !irSince) irSince = now;
  if (!blocked && irSince) {
    if (now - irSince >= 100 && now - irSince < 3000) uses++;
    irSince = 0;
  }
}
