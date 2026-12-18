// অধ্যায় ১৫ – LDR দিয়ে আলোর মিটার (AO পিন)
// সংযোগ: LDR মডিউল VCC → 3V3 (৫ V নয়), GND → GND, AO → GPIO 34
// বোর্ড: "ESP32 Dev Module" · Serial Monitor: 115200 baud
const int LDR_PIN = 34;        // ADC1-এর পিন (মাস্টার পিন-ম্যাপ)
const int SAMPLES = 16;        // কয়েকবার পড়ে গড় করলে মান কম কাঁপে

// নিজের মডিউলে মেপে এই দুটি সংখ্যা বসাও (১৫.৮ অনুচ্ছেদ দেখো)
int darkRaw   = 3800;          // হাত দিয়ে পুরো ঢেকে রাখলে যে মান আসে
int brightRaw = 300;           // টর্চের আলো ফেললে যে মান আসে

int readAverage() {
  long sum = 0;
  for (int i = 0; i < SAMPLES; i++) {
    sum += analogRead(LDR_PIN);
    delay(2);
  }
  return sum / SAMPLES;
}

void setup() {
  Serial.begin(115200);
  Serial.println("LDR আলোর মিটার চালু");
}

void loop() {
  int raw = readAverage();                       // ০–৪০৯৫
  int mv  = analogReadMilliVolts(LDR_PIN);       // মিলিভোল্টে
  int percent = map(raw, darkRaw, brightRaw, 0, 100);   // অন্ধকার = ০%, উজ্জ্বল = ১০০%
  percent = constrain(percent, 0, 100);

  Serial.printf("raw=%4d  mV=%4d  আলো=%3d%%  ", raw, mv, percent);
  for (int i = 0; i < percent / 5; i++) Serial.print('#');   // ছোট্ট বার-চার্ট
  Serial.println();
  delay(500);
}
