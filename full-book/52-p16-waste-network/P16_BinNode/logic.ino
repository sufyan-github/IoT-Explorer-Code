// P16 – logic.ino: ১০ মিনিটের খাতা, সরলরেখা দিয়ে ভরার হার, কবে ভরবে, জরুরি-মান

float sinceH() { return (millis() - emptiedAt) / 3600000.0; }

void fitRate() {                     // শেষ FIT_N বিন্দুর সবচেয়ে কাছ দিয়ে রেখা
  int n = min(histCount, FIT_N);
  if (n < 4) { rateH = 0; hoursToFull = -1; return; }   // অন্তত ৪০ মিনিটের তথ্য
  float sx = 0, sy = 0, sxy = 0, sxx = 0;
  for (int i = 0; i < n; i++) {
    float x = i * (LOG_MS / 3600000.0);     // ঘণ্টায়
    float y = hist[(histHead - n + i + HIST_N) % HIST_N];
    sx += x; sy += y; sxy += x * y; sxx += x * x;
  }
  rateH = (n * sxy - sx * sy) / (n * sxx - sx * sx);    // ঢাল: % প্রতি ঘণ্টা
  hoursToFull = (rateH > 0.5 && !isnan(fillPct)) ? (100 - fillPct) / rateH : -1;
}

void logPoint() {
  if (isnan(fillPct)) return;
  hist[histHead] = (uint8_t)lround(fillPct);
  histHead = (histHead + 1) % HIST_N;
  if (histCount < HIST_N) histCount++;
  fitRate();
}

void markEmptied(const char *why) {         // খালি করা হলো: খাতা আর গোনা নতুন করে
  histCount = 0; histHead = 0; rateH = 0; hoursToFull = -1;
  uses = 0; emptiedAt = millis();
  digitalWrite(BUZZER_PIN, HIGH); delay(80); digitalWrite(BUZZER_PIN, LOW);
  Serial.printf("খালি করা হলো (%s)\n", why);
}

int computeScore() {                        // ০–১০০: বড় মানে আগে নিতে হবে
  if (!isnan(tempC) && tempC >= HOT_C) return 100;
  if (millis() - lastGood > 60000) return 50;          // সেন্সর চুপ: গিয়ে দেখো
  int s = isnan(fillPct) ? 0 : lround(fillPct);
  if (hoursToFull >= 0 && hoursToFull < 6) s += 15;    // শিগগির ভরবে
  if (ratio < SMELL) s += 20;                          // দুর্গন্ধ
  if (!isnan(tempC) && tempC >= WARM_C && sinceH() > 24) s += 10;  // গরমে ১ দিন+
  return min(s, 100);
}

void updateState() {
  score = computeScore();
  BinState old = state;
  if (!isnan(tempC) && tempC >= HOT_C) state = B_FIRE;
  else if (millis() - lastGood > 60000) state = B_FAULT;
  else {
    int gap = (old == B_NOW || old == B_SOON) ? 5 : 0;  // নামার সময় ৫ ফাঁক
    if (score >= LV_NOW - (old == B_NOW ? gap : 0)) state = B_NOW;
    else if (score >= LV_SOON - gap) state = B_SOON;
    else state = B_OK;
  }
  if (state != old)
    Serial.printf("অবস্থা %d → %d · মান %d · ভরা %.0f%%\n",
                  old, state, score, fillPct);
}
