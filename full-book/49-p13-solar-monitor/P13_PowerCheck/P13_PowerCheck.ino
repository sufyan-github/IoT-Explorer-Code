// প্রকল্প P13 (অধ্যায় ৪৯) – শক্তি-পরীক্ষা: ব্যাটারি, প্যানেল, সেন্সরের বিদ্যুৎ
// সংযোগ: ব্যাটারি B+ → ১০০ kΩ → GPIO 35 → ১০০ kΩ → GND
//        প্যানেল + → ১০০ kΩ → GPIO 32 → ৪৭ kΩ → GND · সেন্সরের VCC ← GPIO 14
// Serial 115200: s = সেন্সরের বিদ্যুৎ চালু/বন্ধ (মাল্টিমিটারে প্রবাহের পার্থক্য দেখো)
const int BATT_PIN = 35, PANEL_PIN = 32, SENSOR_PWR = 14;
const float BATT_RATIO = 2.0;                   // (১০০ + ১০০) ÷ ১০০
const float PANEL_RATIO = (100.0 + 47.0) / 47.0;  // ≈ ৩.১৩
bool sensorsOn = false;

float readVolts(int pin, float ratio) {         // ৮টি মাপের গড়, মিলিভোল্টে
  uint32_t mv = 0;
  for (int i = 0; i < 8; i++) mv += analogReadMilliVolts(pin);
  return mv / 8.0 / 1000.0 * ratio;
}

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR_PWR, OUTPUT);
  digitalWrite(SENSOR_PWR, LOW);
  Serial.println("ব্যাটারি · প্যানেল · চার্জ হচ্ছে? · সেন্সর");
}

void loop() {
  if (Serial.available() && Serial.read() == 's') {
    sensorsOn = !sensorsOn;
    digitalWrite(SENSOR_PWR, sensorsOn);
  }
  float vb = readVolts(BATT_PIN, BATT_RATIO);
  float vp = readVolts(PANEL_PIN, PANEL_RATIO);
  bool charging = vp > vb + 0.5;          // প্যানেল যথেষ্ট উঁচু হলে তবেই চার্জ
  Serial.printf("ব্যাটারি %.2f V · প্যানেল %.2f V · %s · সেন্সর %s\n", vb, vp,
                charging ? "চার্জ হতে পারে" : "চার্জ নয়",
                sensorsOn ? "চালু" : "বন্ধ");
  delay(1000);
}
