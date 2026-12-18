// P19 – probes.ino: DS18B20 (নিজেদের লেখা 1-Wire), অ্যানালগ গড়, pH-ঘোলাভাব-TDS-এর সূত্র

// ---- 1-Wire: এক তারে কথা। ESP32 শুধু লাইন টেনে নামায়; ছেড়ে দিলে পুল-আপ রোধ HIGH করে ----
bool owReset() {                                  // ৪৮০ µs LOW, তারপর সেন্সর বলে "আছি"
  digitalWrite(OW_PIN, LOW); delayMicroseconds(480);
  noInterrupts();
  digitalWrite(OW_PIN, HIGH); delayMicroseconds(70);
  bool present = digitalRead(OW_PIN) == LOW;
  interrupts();
  delayMicroseconds(410);
  return present;
}

void owWriteBit(bool b) {                         // ১ = ছোট LOW, ০ = লম্বা LOW
  noInterrupts();
  digitalWrite(OW_PIN, LOW); delayMicroseconds(b ? 6 : 60);
  digitalWrite(OW_PIN, HIGH); delayMicroseconds(b ? 64 : 10);
  interrupts();
}

bool owReadBit() {                                // নামিয়ে ছাড়ো, ৯ µs পর দেখো সেন্সর কী রেখেছে
  noInterrupts();
  digitalWrite(OW_PIN, LOW); delayMicroseconds(6);
  digitalWrite(OW_PIN, HIGH); delayMicroseconds(9);
  bool b = digitalRead(OW_PIN);
  interrupts();
  delayMicroseconds(55);
  return b;
}

void owWrite(uint8_t v) {                         // ছোট বিট আগে
  for (int i = 0; i < 8; i++) owWriteBit((v >> i) & 1);
}

uint8_t owRead() {
  uint8_t v = 0;
  for (int i = 0; i < 8; i++) if (owReadBit()) v |= 1 << i;
  return v;
}

uint8_t crc8(const uint8_t *d, int n) {           // Dallas/Maxim CRC-8: তারে গোলমাল ধরে
  uint8_t c = 0;
  for (int i = 0; i < n; i++) {
    uint8_t b = d[i];
    for (int j = 0; j < 8; j++) {
      bool mix = (c ^ b) & 1;
      c >>= 1; b >>= 1;
      if (mix) c ^= 0x8C;
    }
  }
  return c;
}

bool dsStart() {                                  // মাপতে বলো; সেন্সরের লাগে ৭৫০ ms
  if (!owReset()) return false;
  owWrite(0xCC); owWrite(0x44);                   // Skip ROM · Convert T
  return true;
}

float dsRead() {
  if (!owReset()) return NAN;                     // তার খোলা বা পুল-আপ নেই
  owWrite(0xCC); owWrite(0xBE);                   // Skip ROM · Read Scratchpad
  uint8_t d[9];
  for (int i = 0; i < 9; i++) d[i] = owRead();
  if (crc8(d, 8) != d[8]) return NAN;             // যাচাই মেলেনি: মান বাদ
  float t = (int16_t)(d[1] << 8 | d[0]) / 16.0;   // প্রতি ধাপ ১/১৬ °C
  if (t < -10 || t >= 85) return NAN;             // ৮৫ °C = চালুর পরের মান, মাপা হয়নি
  return t;
}

// ---- অ্যানালগ: n বার পড়ে সাজাও, মাঝের অর্ধেকের গড় (হঠাৎ লাফ বাদ যায়) ----
float readMv(int pin, int n) {
  int v[40];
  n = constrain(n, 4, 40);
  for (int i = 0; i < n; i++) { v[i] = analogReadMilliVolts(pin); delay(2); }
  for (int i = 1; i < n; i++) {                   // ছোট থেকে বড়ে সাজানো
    int x = v[i], j = i - 1;
    while (j >= 0 && v[j] > x) { v[j + 1] = v[j]; j--; }
    v[j + 1] = x;
  }
  long sum = 0;
  for (int i = n / 4; i < n - n / 4; i++) sum += v[i];
  return (float)sum / (n - 2 * (n / 4));
}

// pH: দুই বাফারের মাপ দিয়ে সরলরেখা। ইলেকট্রোডের ঢাল তাপে বাড়ে (নার্নস্ট), তাই ঠিক করা
float phFromMv(float mv, float tC) {
  if (fabs(ph686 - ph400) < 50) return NAN;       // ক্যালিব্রেশন হয়নি
  float perMv = (6.86 - 4.00) / (ph686 - ph400);  // প্রতি mV-এ কত pH (ঋণাত্মক)
  if (!isnan(tC)) perMv *= 298.15 / (tC + 273.15);
  float p = 6.86 + (mv - ph686) * perMv;
  return (p < 0 || p > 14) ? NAN : p;
}

// ঘোলাভাব সূচক: পরিষ্কার পানির চেয়ে কত শতাংশ কম আলো পৌঁছাল
float turbFromMv(float mv) {
  if (clearMv < 500) return NAN;
  return constrain((clearMv - mv) / clearMv * 100.0, 0.0, 100.0);
}

// TDS: পরিবাহিতা থেকে ppm (মডিউলের নির্মাতার বক্ররেখা); আগে ২৫ °C-এ ফেরানো হয়
float tdsFromMv(float mv, float tC) {
  float t = isnan(tC) ? 25.0 : tC;
  float v = mv / 1000.0 / (1.0 + 0.02 * (t - 25.0));   // প্রতি °C-এ প্রায় ২% বদলায়
  float ppm = (133.42 * v * v * v - 255.86 * v * v + 857.39 * v) * 0.5;
  return max(ppm, 0.0f);
}
