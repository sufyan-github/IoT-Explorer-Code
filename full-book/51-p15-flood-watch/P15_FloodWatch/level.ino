// P15 – level.ino: তাপ-সংশোধিত দূরত্ব, ৫ মাপের মধ্যমা, উচ্চতা, বাড়ার হার

float soundSpeed(float tC) {                // m/s: c ≈ ৩৩১.৩ + ০.৬০৬ × তাপ
  if (isnan(tC)) tC = 25;
  return 331.3 + 0.606 * tC;
}

float readCm() {                            // একবার মাপ; উত্তর নেই = −১
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return us ? us * soundSpeed(tempC) / 20000.0 : -1;
}

bool measureLevel() {                       // ৫টি মাপ, ৬০ ms ফাঁকে; মধ্যমা
  float v[5]; int n = 0;
  for (int i = 0; i < 5; i++) {
    float d = readCm();
    if (d > 2 && d < mountCm + 20) v[n++] = d;    // অসম্ভব মান বাদ
    delay(60);
  }
  if (n < 3) return false;                  // যথেষ্ট ভালো মাপ নেই
  for (int i = 1; i < n; i++)               // ছোট সাজানো (অধ্যায় ৩০-এর মধ্যমা)
    for (int j = i; j > 0 && v[j] < v[j - 1]; j--) {
      float t = v[j]; v[j] = v[j - 1]; v[j - 1] = t;
    }
  levelCm = mountCm - v[n / 2];             // শূন্য-দাগ থেকে পানির উচ্চতা
  return true;
}

int histIndex(int i) { return (histHead - histCount + i + HIST_N) % HIST_N; }

void logPoint() {                  // ৫ মিনিটে এক বিন্দু; ৩০ মিনিটের বদল থেকে হার
  if (isnan(levelCm)) return;
  hist[histHead] = lround(levelCm * 10);
  histHead = (histHead + 1) % HIST_N;
  if (histCount < HIST_N) histCount++;
  if (histCount >= 7) {                     // এখন আর ৬ বিন্দু (৩০ মিনিট) আগের তুলনা
    float before = hist[histIndex(histCount - 7)] / 10.0;
    rateCmH = (levelCm - before) * 2;       // ৩০ মিনিটের বদল × ২ = ঘণ্টায়
  }
}
