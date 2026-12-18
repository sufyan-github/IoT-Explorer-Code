// অধ্যায় ১৮ – পরিষ্কার বাতাসের তুলনায় পরিবর্তন: তিন রঙের বাতি
// সংযোগ: VCC → VIN (৫ V), GND → GND, AO → ১০ kΩ/১০ kΩ বিভাজক → GPIO 33
//        সবুজ LED GPIO 26, হলুদ GPIO 27, লাল GPIO 25 (প্রতিটি ২২০ Ω দিয়ে)
const int GAS_PIN = 33;
const int RED_PIN = 25, GREEN_PIN = 26, YELLOW_PIN = 27;
const float DIVIDER = 2.0;
const unsigned long WARMUP_MS = 180000UL;    // অন্তত ৩ মিনিট গরম হওয়া

float baseline = 0;                          // পরিষ্কার বাতাসে AO-এর মান

float sensorVolts() {
  long mv = 0;
  for (int i = 0; i < 32; i++) mv += analogReadMilliVolts(GAS_PIN);
  return (mv / 32.0) / 1000.0 * DIVIDER;
}

void showLeds(bool g, bool y, bool r) {
  digitalWrite(GREEN_PIN, g); digitalWrite(YELLOW_PIN, y); digitalWrite(RED_PIN, r);
}

void setup() {
  Serial.begin(115200);
  pinMode(RED_PIN, OUTPUT); pinMode(GREEN_PIN, OUTPUT); pinMode(YELLOW_PIN, OUTPUT);
  Serial.println("গরম হচ্ছে (৩ মিনিট)। খোলা জানালার পাশে, পরিষ্কার বাতাসে রাখো।");
  while (millis() < WARMUP_MS) {             // গরম হওয়ার সময় হলুদ মিটমিট
    showLeds(false, (millis() / 500) % 2, false);
    delay(100);
  }
  float sum = 0;
  for (int i = 0; i < 30; i++) { sum += sensorVolts(); delay(1000); }   // ৩০ সেকেন্ডের গড়
  baseline = sum / 30;
  Serial.printf("পরিষ্কার বাতাসের মান: %.3f V\n", baseline);
}

void loop() {
  float v = sensorVolts();
  float rise = (v - baseline) / baseline * 100.0;   // পরিষ্কার বাতাসের চেয়ে কত % বেশি

  if (rise < 20)      showLeds(true, false, false);   // সবুজ: প্রায় পরিষ্কার
  else if (rise < 50) showLeds(false, true, false);   // হলুদ: কিছু পরিবর্তন
  else                showLeds(false, false, true);   // লাল: অনেক পরিবর্তন

  Serial.printf("AO = %.3f V  পরিষ্কার বাতাসের চেয়ে %+.0f%%\n", v, rise);
  delay(2000);
}
