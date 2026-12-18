// অধ্যায় ৪ – PWM দেখো: অন-বোর্ড LED ধীরে ধীরে উজ্জ্বল ও ম্লান
// বোর্ড: "ESP32 Dev Module" · অনেক ৩০-পিন বোর্ডে নীল LED GPIO 2-তে
const int LED_PIN = 2;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  for (int duty = 0; duty <= 255; duty++) {   // ০% থেকে ১০০% ডিউটি
    analogWrite(LED_PIN, duty);
    delay(8);
  }
  for (int duty = 255; duty >= 0; duty--) {   // আবার কমিয়ে ০%
    analogWrite(LED_PIN, duty);
    delay(8);
  }
}
