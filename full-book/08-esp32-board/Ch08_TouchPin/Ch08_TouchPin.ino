// অধ্যায় ৮ – স্পর্শ-পিন: একটি জাম্পার তারই হবে "টাচ বোতাম"
// সংযোগ: GPIO 32 (T9)-এ একটি জাম্পার তার; তারের খোলা মাথা আঙুল দিয়ে ছোঁও
// বোর্ড: "ESP32 Dev Module" · Serial Monitor: 115200 baud
const int TOUCH_PIN = T9;     // T9 = GPIO 32
const int LED_PIN   = 2;      // অন-বোর্ড LED
int threshold = 0;            // শুরুতে মেপে ঠিক করব

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(LED_PIN, OUTPUT);
  long sum = 0;                          // না-ছোঁয়া অবস্থার গড় মান
  for (int i = 0; i < 20; i++) { sum += touchRead(TOUCH_PIN); delay(20); }
  int idle = sum / 20;
  threshold = idle * 2 / 3;              // মান এর নিচে নামলে "ছোঁয়া" ধরব
  Serial.printf("না-ছোঁয়া মান: %d, সীমা: %d\n", idle, threshold);
}

void loop() {
  int v = touchRead(TOUCH_PIN);          // ছুঁলে মান কমে যায় (ESP32)
  bool touched = (v < threshold);
  digitalWrite(LED_PIN, touched ? HIGH : LOW);
  Serial.printf("touch=%d  %s\n", v, touched ? "ছোঁয়া!" : "");
  delay(200);
}
