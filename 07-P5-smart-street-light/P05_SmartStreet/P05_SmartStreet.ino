// প্রকল্প P5 (অধ্যায় ৪০) – স্মার্ট সড়কবাতি: দিনে বন্ধ, রাতে মৃদু, কেউ এলে পূর্ণ
// সংযোগ: P05_LampTest-এর মতো (LDR 34, PIR 39, বাতি 25, 26, 27)

// ---- সেটিং (P05_LampTest দিয়ে মেপে বসাও) ----
const int DUSK_ON = 2600, DAWN_OFF = 2200;    // LDR: এর বেশি = রাত, এর কম = দিন
const unsigned long CONFIRM_MS = 20000;       // আলো এতক্ষণ টানা বদলালে তবেই মানি
const float DIM_PCT = 20, FULL_PCT = 100;     // চোখে মৃদু আর পূর্ণ উজ্জ্বলতা
const unsigned long HOLD_MS = 15000;          // শেষ গতির পর কতক্ষণ পূর্ণ
const unsigned long WAVE_MS = 400;            // পরের খুঁটি কত দেরিতে জ্বলবে
const unsigned long WARMUP_MS = 60000;        // PIR স্থির হওয়ার সময় (অধ্যায় ২০)
const float LAMP_WATT = 40;                   // আসল সড়কবাতি ধরে হিসাব (৪০ W)

// ---- পিন ----
const int LDR_PIN = 34, PIR_PIN = 39;
const int LAMP[3] = {25, 26, 27};
const int BITS = 10, MAXD = (1 << BITS) - 1;

bool night = false;
unsigned long changeSince = 0;                // কখন থেকে আলো উল্টো দিকে
unsigned long lastMotion = 0, motionStart = 0;
float level[3] = {0, 0, 0};                   // প্রতিটি বাতি এখন কত %
double usedLampSec = 0, fullLampSec = 0;      // শক্তির হিসাব (বাতি-সেকেন্ড)

void lampSet(int i, float pct) {              // গামা ২.২ (অধ্যায় ৩০)
  ledcWrite(LAMP[i], (uint32_t)(pow(pct / 100.0, 2.2) * MAXD + 0.5));
}

bool pirHigh() {                       // দুবার পড়ে মিললে তবে মানি (অধ্যায় ২০)
  int a = digitalRead(PIR_PIN);
  delayMicroseconds(200);
  return a == HIGH && digitalRead(PIR_PIN) == HIGH;
}

void updateNight(unsigned long now) {         // সন্ধ্যা-ভোর: দুই সীমা + সময়ের শর্ত
  int raw = analogRead(LDR_PIN);
  bool wantsChange = night ? (raw < DAWN_OFF) : (raw > DUSK_ON);
  if (!wantsChange) { changeSince = 0; return; }
  if (changeSince == 0) changeSince = now;
  if (now - changeSince >= CONFIRM_MS) {
    night = !night;
    changeSince = 0;
    Serial.println(night ? "সন্ধ্যা: বাতি মৃদু জ্বলল" : "ভোর: বাতি নিভল");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  for (int i = 0; i < 3; i++) { ledcAttach(LAMP[i], 5000, BITS); lampSet(i, 0); }
  night = analogRead(LDR_PIN) > DUSK_ON;      // চালুর মুহূর্তে যা দেখি
}

void loop() {
  static unsigned long tLight = 0, tStep = 0, tReport = 0;
  unsigned long now = millis();

  if (now - tLight >= 500) { tLight = now; updateNight(now); }

  bool pirReady = now >= WARMUP_MS;
  if (pirReady && pirHigh()) {
    if (now - lastMotion >= HOLD_MS) motionStart = now;  // নতুন আগমন: ঢেউ
    lastMotion = now;
  }
  bool busy = lastMotion != 0 && now - lastMotion < HOLD_MS;

  if (now - tStep >= 10) {              // প্রতি ১০ ms: প্রতিটি বাতি লক্ষ্যের দিকে
    float dt = tStep ? (now - tStep) / 1000.0 : 0;   // প্রথমবার ০
    tStep = now;
    for (int i = 0; i < 3; i++) {
      float target = 0;
      if (night) {
        bool reached = busy && now - motionStart >= i * WAVE_MS;
        target = (!pirReady || reached) ? FULL_PCT : DIM_PCT;  // PIR অপ্রস্তুত: পূর্ণ
      }
      if (level[i] < target) level[i] = min(target, level[i] + 2.0f);   // দ্রুত জ্বলে
      if (level[i] > target) level[i] = max(target, level[i] - 0.5f);   // ধীরে কমে
      lampSet(i, level[i]);
      usedLampSec += pow(level[i] / 100.0, 2.2) * dt;   // শক্তি ডিউটির সমানুপাতিক
      if (night) fullLampSec += dt;           // তুলনা: সারারাত পূর্ণ জ্বললে
    }
  }

  if (night && now - tReport >= 60000) {      // প্রতি মিনিটে শক্তির হিসাব
    tReport = now;
    double saved = 100.0 * (1 - usedLampSec / fullLampSec);
    Serial.printf("ব্যবহার %.2f Wh (সারারাত পূর্ণে %.2f Wh) · সাশ্রয় %.0f%%\n",
                  usedLampSec * LAMP_WATT / 3600,
                  fullLampSec * LAMP_WATT / 3600, saved);
  }
}
