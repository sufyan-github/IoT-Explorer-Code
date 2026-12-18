// অধ্যায় ১৭ – মাটির আর্দ্রতা মাপা (ক্ষয় কমাতে শুধু মাপার সময় বিদ্যুৎ)
// সংযোগ: কন্ট্রোল বোর্ড VCC → GPIO 14, GND → GND, AO → GPIO 32
//        প্রোবের দুই পিন → কন্ট্রোল বোর্ডের দুই পিন (যেকোনো দিকে)
const int POWER_PIN = 14;      // সেন্সরের বিদ্যুৎ (মাস্টার পিন-ম্যাপ)
const int SOIL_PIN  = 32;      // ADC1-এর পিন

// নিজের মাটি ও সেন্সরে মেপে বসাও (১৭.৮ অনুচ্ছেদ)
int dryRaw = 3900;             // শুকনো মাটিতে যে মান আসে
int wetRaw = 1500;             // সদ্য পানি দেওয়া মাটিতে যে মান আসে

int readSoil() {
  digitalWrite(POWER_PIN, HIGH);         // সেন্সর চালু
  delay(50);                             // স্থির হওয়ার সময়
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(SOIL_PIN);
  digitalWrite(POWER_PIN, LOW);          // সঙ্গে সঙ্গে বন্ধ
  return sum / 16;
}

void setup() {
  Serial.begin(115200);
  pinMode(POWER_PIN, OUTPUT);
  digitalWrite(POWER_PIN, LOW);
}

void loop() {
  int raw = readSoil();
  int moist = constrain(map(raw, dryRaw, wetRaw, 0, 100), 0, 100);  // শুকনো ০, ভেজা ১০০

  const char *label;
  if (moist < 20)      label = "খুব শুকনো: এখনই পানি দাও";
  else if (moist < 40) label = "শুকিয়ে আসছে";
  else if (moist < 85) label = "ঠিক আছে";
  else                 label = "খুব ভেজা: পানি দিয়ো না";

  Serial.printf("raw=%4d  আর্দ্রতা=%3d%%  %s\n", raw, moist, label);
  delay(5000);                           // প্রতি ৫ সেকেন্ডে একবার
}
