// অধ্যায় ২ – প্রথম প্রাণের চিহ্ন: বোর্ডের LED জ্বালানো-নেভানো
// বোর্ড: "ESP32 Dev Module" · অনেক ৩০-পিন বোর্ডে নীল LED-টি GPIO 2-তে যুক্ত থাকে
const int LED_PIN = 2;          // অন-বোর্ড LED

void setup() {
  pinMode(LED_PIN, OUTPUT);     // GPIO 2-কে আউটপুট বানাও
}

void loop() {
  digitalWrite(LED_PIN, HIGH);  // LED জ্বালাও
  delay(500);                   // আধা সেকেন্ড অপেক্ষা
  digitalWrite(LED_PIN, LOW);   // LED নেভাও
  delay(500);                   // আবার আধা সেকেন্ড
}
