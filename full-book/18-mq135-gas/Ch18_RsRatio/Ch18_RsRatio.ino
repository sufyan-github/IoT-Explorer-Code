// অধ্যায় ১৮ – সেন্সরের রোধের অনুপাত Rs/R0 (স্প্রেডশিটের জন্য CSV)
// সংযোগ: VCC → VIN (৫ V), GND → GND, AO → ১০ kΩ/১০ kΩ বিভাজক → GPIO 33
const int GAS_PIN = 33;
const float DIVIDER = 2.0;
const float VC = 5.0;                  // মডিউলের সরবরাহ (VIN-এ মেপে বসাও)
const unsigned long WARMUP_MS = 180000UL;

float r0Factor = 0;                    // পরিষ্কার বাতাসে (VC − V) / V

float sensorVolts() {
  long mv = 0;
  for (int i = 0; i < 32; i++) mv += analogReadMilliVolts(GAS_PIN);
  return (mv / 32.0) / 1000.0 * DIVIDER;
}

float rsFactor(float v) {              // Rs = RL × (VC − V) / V; RL কাটাকাটি যায়
  if (v < 0.05) v = 0.05;              // শূন্য দিয়ে ভাগ এড়াতে
  return (VC - v) / v;
}

void setup() {
  Serial.begin(115200);
  delay(WARMUP_MS);                    // গরম হওয়ার অপেক্ষা
  float sum = 0;
  for (int i = 0; i < 30; i++) { sum += sensorVolts(); delay(1000); }
  r0Factor = rsFactor(sum / 30);       // পরিষ্কার বাতাসের ভিত্তি
  Serial.println("seconds,AO_volts,Rs_over_R0");
}

void loop() {
  float v = sensorVolts();
  float ratio = rsFactor(v) / r0Factor;    // ১ = পরিষ্কার বাতাসের মতো; কম = গ্যাস বেশি
  Serial.printf("%lu,%.3f,%.3f\n", millis() / 1000, v, ratio);
  delay(10000);
}
