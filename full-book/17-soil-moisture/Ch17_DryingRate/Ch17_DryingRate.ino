// অধ্যায় ১৭ – মাটি কত দ্রুত শুকাচ্ছে? কখন পানি লাগবে, আন্দাজ করো
// সংযোগ: VCC → GPIO 14, GND → GND, AO → GPIO 32
const int POWER_PIN = 14;
const int SOIL_PIN  = 32;
int dryRaw = 3900, wetRaw = 1500;        // নিজের মাপ বসাও
const int WATER_AT = 30;                 // এই শতাংশে নামলে পানি দিতে হবে
const unsigned long STEP_MS = 60000UL;   // প্রতি ১ মিনিটে মাপা (ক্লাসে দ্রুত দেখতে)

float lastMoist = -1;
unsigned long lastTime = 0;

float moisturePercent() {
  digitalWrite(POWER_PIN, HIGH);
  delay(50);
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(SOIL_PIN);
  digitalWrite(POWER_PIN, LOW);
  float m = (float)(sum / 16 - dryRaw) * 100.0 / (wetRaw - dryRaw);
  return constrain(m, 0, 100);
}

void setup() {
  Serial.begin(115200);
  pinMode(POWER_PIN, OUTPUT);
  digitalWrite(POWER_PIN, LOW);
}

void loop() {
  float m = moisturePercent();
  unsigned long now = millis();
  if (lastMoist >= 0) {
    float hours = (now - lastTime) / 3600000.0;          // কত ঘণ্টা পেরোল
    float rate = (lastMoist - m) / hours;                 // প্রতি ঘণ্টায় কত % শুকাল
    Serial.printf("আর্দ্রতা %.1f%%  শুকানোর হার %.1f%% প্রতি ঘণ্টা", m, rate);
    if (rate > 0.1 && m > WATER_AT) {
      Serial.printf("  →  আনুমানিক %.1f ঘণ্টা পর পানি লাগবে", (m - WATER_AT) / rate);
    }
    Serial.println();
  }
  lastMoist = m;
  lastTime = now;
  delay(STEP_MS);
}
