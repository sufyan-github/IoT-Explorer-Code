// অধ্যায় ৯ – ব্রেডবোর্ডে প্রথম সার্কিট: বাইরের LED জ্বালানো-নেভানো
// সংযোগ: GPIO 25 → ২২০ Ω রোধ → LED-এর লম্বা পা; LED-এর ছোট পা → GND রেল
// বোর্ড: "ESP32 Dev Module"
const int LED_PIN = 25;     // মাস্টার পিন-ম্যাপের লাল LED

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);  // LED জ্বলে
  delay(1000);
  digitalWrite(LED_PIN, LOW);   // LED নেভে
  delay(1000);
}
