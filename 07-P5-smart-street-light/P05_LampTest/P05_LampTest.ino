// প্রকল্প P5 (অধ্যায় ৪০) – অংশ-পরীক্ষা: তিন বাতির তিন উজ্জ্বলতা, LDR-এর মান, PIR
// সংযোগ: LDR AO → 34 (VCC → 3V3) · PIR OUT → 39 (VCC → VIN)
//        বাতি ১, ২, ৩: GPIO 25, 26, 27 → ২২০ Ω → LED → GND
const int LDR_PIN = 34, PIR_PIN = 39;
const int LAMP[3] = {25, 26, 27};
const int BITS = 10, MAXD = (1 << BITS) - 1;    // ১০ বিট: ০–১০২৩ (অধ্যায় ৩০)

void lampSet(int i, float pct) {                 // উজ্জ্বলতা % → গামা দিয়ে ডিউটি
  float x = pct / 100.0;
  ledcWrite(LAMP[i], (uint32_t)(pow(x, 2.2) * MAXD + 0.5));
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  for (int i = 0; i < 3; i++) ledcAttach(LAMP[i], 5000, BITS);
}

void loop() {
  const float levels[3] = {0, 20, 100};          // বন্ধ, মৃদু, পূর্ণ
  for (int k = 0; k < 3; k++) {
    for (int i = 0; i < 3; i++) lampSet(i, levels[k]);
    int raw = analogRead(LDR_PIN);
    bool motion = digitalRead(PIR_PIN) == HIGH;
    Serial.printf("বাতি %3.0f%% · LDR %4d (বেশি = অন্ধকার) · PIR %s\n",
                  levels[k], raw, motion ? "গতি" : "-");
    delay(2000);
  }
}
