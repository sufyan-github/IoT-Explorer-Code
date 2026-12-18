// প্রকল্প P16 (অধ্যায় ৫২) – বিন-প্রস্তুতি: খালি বিনের গভীরতা, গন্ধের ভিত্তি, নম্বর
// সংযোগ: HC-SR04 TRIG → 18, ECHO → ১ kΩ → 19 → ২ kΩ → GND (ঢাকনার নিচে, নিচমুখী)
//        MQ-135 AO → ১০ kΩ/১০ kΩ বিভাজক → 33 · DHT11 → 4 · IR → 36 (বিনের মুখে)
// Serial 115200: e = খালি বিনের গভীরতা রাখো · b = গন্ধের ভিত্তি (খালি, পরিষ্কার বিন)
//                i2 = এটি ২ নম্বর বিন · প্রতি সেকেন্ডে ভরা %, গন্ধ, তাপ, IR
#include <DHT.h>
#include <Preferences.h>

const int TRIG_PIN = 18, ECHO_PIN = 19, GAS_PIN = 33, IR_PIN = 36;
const float TOP_GAP = 5;                // সেন্সরের এত কাছে ময়লা = ১০০%
const float VC = 5.0, DIVIDER = 2.0;    // MQ-135-এর হিসাব (অধ্যায় ১৮, ৪১)
DHT dht(4, DHT11);
Preferences prefs;
float depthCm = 40, r0 = 1;             // খালি বিনের গভীরতা, পরিষ্কার বাতাসের Rs/RL
int binId = 1;

float readCm() {                        // একটি মাপ (অধ্যায় ১৯); উত্তর নেই = −১
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return us ? us * 0.0343 / 2 : -1;
}

float medianCm() {                      // ৫টি মাপের মধ্যমা (অধ্যায় ৩০, ৫১)
  float v[5]; int n = 0;
  for (int i = 0; i < 5; i++) {
    float d = readCm();
    if (d > 2) v[n++] = d;
    delay(60);
  }
  if (n < 3) return -1;
  for (int i = 1; i < n; i++)
    for (int j = i; j > 0 && v[j] < v[j - 1]; j--) {
      float t = v[j]; v[j] = v[j - 1]; v[j - 1] = t;
    }
  return v[n / 2];
}

float rsFactor() {                      // Rs ÷ RL = (VC − V) ÷ V (অধ্যায় ৪১)
  long mv = 0;
  for (int i = 0; i < 32; i++) mv += analogReadMilliVolts(GAS_PIN);
  float v = max(mv / 32.0f / 1000.0f * DIVIDER, 0.05f);
  return (VC - v) / v;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT); pinMode(IR_PIN, INPUT);
  dht.begin();
  prefs.begin("p16", false);
  depthCm = prefs.getFloat("depth", 40);
  r0 = prefs.getFloat("r0", 1);
  binId = prefs.getInt("id", 1);
  Serial.printf("বিন %d · গভীরতা %.1f সেমি · গন্ধের ভিত্তি %.3f\n",
                binId, depthCm, r0);
  Serial.println("MQ-135 গরম হতে ৩ মিনিট সময় দাও, তারপর b");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'e') {                     // খালি বিনে: সেন্সর থেকে তলা পর্যন্ত
      float d = medianCm();
      if (d > TOP_GAP + 10) { depthCm = d; prefs.putFloat("depth", d); }
      Serial.printf("গভীরতা %.1f সেমি\n", depthCm);
    } else if (c == 'b') {              // খালি, পরিষ্কার বিনে ১০ s-এর গড়
      float s = 0;
      for (int i = 0; i < 10; i++) { s += rsFactor(); delay(1000); }
      r0 = s / 10; prefs.putFloat("r0", r0);
      Serial.printf("গন্ধের ভিত্তি %.3f\n", r0);
    } else if (c == 'i') {
      int n = Serial.parseInt();
      if (n >= 1 && n <= 9) { binId = n; prefs.putInt("id", n); }
      Serial.printf("বিনের নম্বর %d\n", binId);
    }
    while (Serial.available()) Serial.read();
  }
  float d = medianCm();
  float fill = d < 0 ? NAN : (depthCm - d) / (depthCm - TOP_GAP) * 100;
  fill = constrain(fill, 0, 100);
  Serial.printf("দূরত্ব %.1f সেমি · ভরা %.0f%% · গন্ধ %.2f · তাপ %.0f °C · IR %s\n",
                d, fill, rsFactor() / r0, dht.readTemperature(),
                digitalRead(IR_PIN) == LOW ? "বাধা" : "খোলা");
  delay(1000);
}
