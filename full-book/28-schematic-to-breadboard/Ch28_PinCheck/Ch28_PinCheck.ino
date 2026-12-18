// অধ্যায় ২৮ – স্ব-পরীক্ষা: প্রতিটি LED একে একে জ্বালাও, বোতামের অবস্থা জানাও
// সার্কিট: চার-শাখার স্কিম্যাটিক (GPIO 25/26/27 → ২২০ Ω → LED → GND; 17 → বোতাম → GND)
// Serial Monitor: 115200 baud
const int LED_PINS[] = {25, 26, 27};
const char* LED_NAMES[] = {"লাল", "সবুজ", "হলুদ"};
const int BUTTON_PIN = 17;

void setup() {
  Serial.begin(115200);
  for (int p : LED_PINS) pinMode(p, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.println("স্ব-পরীক্ষা শুরু। প্রতিটি LED এক সেকেন্ড জ্বলবে।");
}

void loop() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    Serial.printf("এখন জ্বলার কথা: %s (GPIO %d)", LED_NAMES[i], LED_PINS[i]);
    unsigned long t0 = millis();
    bool pressed = false;
    while (millis() - t0 < 1000) {               // এক সেকেন্ড ধরে বোতামও দেখি
      if (digitalRead(BUTTON_PIN) == LOW) pressed = true;
    }
    digitalWrite(LED_PINS[i], LOW);
    Serial.println(pressed ? " · বোতাম চাপা হয়েছিল ✔" : "");
  }
  Serial.println("--- এক চক্র শেষ: কোনটি জ্বলেনি? খাতায় লেখো ---");
  delay(1000);
}
