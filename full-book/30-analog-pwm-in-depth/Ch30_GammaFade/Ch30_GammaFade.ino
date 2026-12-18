// অধ্যায় ৩০ – সোজা বনাম গামা-সংশোধিত আলো, আর PWM কম্পাঙ্ক বদলে দেখা
// সংযোগ: লাল LED GPIO 25 আর সবুজ LED GPIO 26, প্রতিটি ২২০ Ω দিয়ে GND-এ · Serial: 115200
// Serial Monitor-এ একটি কম্পাঙ্ক (Hz) লিখে Enter চাপো, যেমন 20, 100, 1000, 30000
const int LIN_PIN = 25, GAM_PIN = 26;
const int BITS = 12;                    // ০–৪০৯৫: নিচের দিকে অনেক সূক্ষ্ম ধাপ
const int MAXD = (1 << BITS) - 1;
const float GAMMA = 2.8;
uint32_t freq = 5000;

void attachBoth() {
  ledcAttach(LIN_PIN, freq, BITS);      // পিন, কম্পাঙ্ক, রেজোলিউশন
  ledcAttach(GAM_PIN, freq, BITS);
}

void setup() {
  Serial.begin(115200);
  attachBoth();
  Serial.println("লাল = সোজা হিসাব · সবুজ = গামা ২.৮");
}

void loop() {
  if (Serial.available()) {
    long f = Serial.readStringUntil('\n').toInt();
    if (f >= 10) {
      uint32_t got = ledcChangeFrequency(LIN_PIN, f, BITS);   // প্রথম পিনের টাইমার বদলাই
      if (got == 0) Serial.printf("%ld Hz-এ %d বিট সম্ভব নয়! (সর্বোচ্চ ≈ %ld Hz)\n",
                                  f, BITS, 80000000L >> BITS);
      else { freq = got; ledcChangeFrequency(GAM_PIN, f, BITS);
             Serial.printf("এখন কম্পাঙ্ক %lu Hz\n", (unsigned long)got); }
    }
  }
  float t = (millis() % 6000) / 3000.0;          // ৬ সেকেন্ডে একবার ওঠা-নামা
  float x = (t < 1) ? t : 2 - t;                 // ০ → ১ → ০ ("চাওয়া উজ্জ্বলতা")
  ledcWrite(LIN_PIN, (uint32_t)(x * MAXD));
  ledcWrite(GAM_PIN, (uint32_t)(pow(x, GAMMA) * MAXD + 0.5));
  delay(10);
}
