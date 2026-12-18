// অধ্যায় ২৩ – অ্যাকটিভ বাজার: প্রথম বিপ
// সংযোগ: বাজার মডিউলের S → GPIO 16, "−" → GND, মাঝের পিন খালি
//        Serial Monitor: 115200 baud
const int BUZZER_PIN = 16;          // মাস্টার পিন-ম্যাপ

void beep(int ms) {                 // ms মিলিসেকেন্ড ধরে বাজাও
  digitalWrite(BUZZER_PIN, HIGH);   // HIGH = বাজে (ভেতরের দোলক নিজেই সুর বানায়)
  delay(ms);
  digitalWrite(BUZZER_PIN, LOW);    // LOW = চুপ
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);    // শুরুতেই চুপ রাখি
  for (int i = 0; i < 3; i++) {     // চালু হওয়ার সংকেত: তিনটি ছোট বিপ
    beep(80);
    delay(120);
  }
  Serial.println("বাজার প্রস্তুত। প্রতি সেকেন্ডে একটি বিপ হবে।");
}

void loop() {
  beep(200);                        // ২০০ ms বিপ
  Serial.println("বিপ!");
  delay(800);                       // ৮০০ ms চুপ → মোট ১ সেকেন্ড
}
