// অধ্যায় ১৫ – স্বয়ংক্রিয় রাতের বাতি (দুই সীমার "হিস্টেরেসিস"সহ)
// সংযোগ: LDR AO → GPIO 34 (VCC → 3V3); GPIO 25 → ২২০ Ω → LED → GND
// আগে Ch15_LightMeter চালিয়ে নিজের ঘরের মান দেখে নিচের দুই সীমা ঠিক করো
const int LDR_PIN = 34;
const int LED_PIN = 25;

const int DARK_ON  = 2600;     // মান এর বেশি হলে (অন্ধকার) বাতি জ্বলবে
const int DARK_OFF = 2200;     // মান এর কম হলে (আলো) বাতি নিভবে

bool lampOn = false;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int raw = analogRead(LDR_PIN);

  if (!lampOn && raw > DARK_ON) {          // অন্ধকার হলো
    lampOn = true;
    Serial.printf("অন্ধকার (%d): বাতি জ্বলল\n", raw);
  } else if (lampOn && raw < DARK_OFF) {   // আলো ফিরল
    lampOn = false;
    Serial.printf("আলো (%d): বাতি নিভল\n", raw);
  }
  digitalWrite(LED_PIN, lampOn ? HIGH : LOW);
  delay(200);
}
