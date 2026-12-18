// অধ্যায় ৮ – বোর্ড-স্বাস্থ্য পরীক্ষা (কোনো তার লাগবে না)
// বোর্ড: "ESP32 Dev Module" · Serial Monitor: 115200 baud
// কাজ: চিপের তথ্য দেখাও; BOOT বোতাম (GPIO 0) চাপলে অন-বোর্ড LED (GPIO 2) জ্বলবে
const int LED_PIN  = 2;   // অন-বোর্ড নীল LED (অনেক ৩০-পিন বোর্ডে)
const int BOOT_BTN = 0;   // BOOT বোতাম: চাপলে GPIO 0 LOW হয়

void setup() {
  Serial.begin(115200);
  delay(1000);                         // Serial Monitor খোলার সময় দাও
  pinMode(LED_PIN, OUTPUT);
  pinMode(BOOT_BTN, INPUT_PULLUP);     // বোতাম না চাপলে HIGH থাকবে

  Serial.println("=== ESP32 বোর্ড-পরীক্ষা ===");
  Serial.printf("চিপ মডেল   : %s (রিভিশন %d)\n",
                ESP.getChipModel(), ESP.getChipRevision());
  Serial.printf("কোর সংখ্যা : %d\n", ESP.getChipCores());
  Serial.printf("CPU গতি    : %lu MHz\n", (unsigned long)ESP.getCpuFreqMHz());
  Serial.printf("ফ্ল্যাশ     : %u MB\n", (unsigned)(ESP.getFlashChipSize() >> 20));
  Serial.printf("ফাঁকা RAM  : %lu বাইট\n", (unsigned long)ESP.getFreeHeap());
  Serial.println("BOOT বোতাম চাপো → LED জ্বলবে");
}

void loop() {
  bool pressed = (digitalRead(BOOT_BTN) == LOW);   // চাপলে LOW
  digitalWrite(LED_PIN, pressed ? HIGH : LOW);
  static bool last = false;
  if (pressed != last) {                           // অবস্থা বদলালে তবেই লেখো
    Serial.println(pressed ? "বোতাম চাপা  → LED জ্বলছে" : "বোতাম ছাড়া → LED নিভে গেছে");
    last = pressed;
  }
  delay(20);
}
