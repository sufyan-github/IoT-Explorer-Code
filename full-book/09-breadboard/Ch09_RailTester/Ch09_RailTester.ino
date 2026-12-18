// অধ্যায় ৯ – ব্রেডবোর্ডের সংযোগ-পরীক্ষক (কন্টিনিউটি টেস্টার)
// সংযোগ: GPIO 17 → ১ kΩ রোধ → "প্রোব" জাম্পার তারের খোলা মাথা
//        অন-বোর্ড LED (GPIO 2) ফল দেখাবে · Serial Monitor: 115200 baud
// সতর্কতা: পরীক্ষার আগে VIN (৫ V) রেলের তার খুলে নাও; প্রোব শুধু GND-সংযুক্ত ছিদ্রে ছোঁয়াবে
const int PROBE_PIN = 17;   // ভেতরের পুল-আপ আছে
const int LED_PIN   = 2;

void setup() {
  Serial.begin(115200);
  pinMode(PROBE_PIN, INPUT_PULLUP);   // প্রোব কোথাও না ছুঁলে HIGH
  pinMode(LED_PIN, OUTPUT);
  Serial.println("প্রোবটি পরীক্ষার ছিদ্রে ছোঁয়াও…");
}

void loop() {
  // প্রোব GND-এর সঙ্গে যুক্ত কোনো ছিদ্র ছুঁলে পিন LOW হয়
  bool a = (digitalRead(PROBE_PIN) == LOW);
  delay(5);
  bool b = (digitalRead(PROBE_PIN) == LOW);   // দুবার পড়ে নিশ্চিত হই
  bool connected = a && b;
  digitalWrite(LED_PIN, connected ? HIGH : LOW);
  static bool last = false;
  if (connected != last) {
    Serial.println(connected ? "সংযুক্ত: এই ছিদ্র GND-এর সঙ্গে যুক্ত" : "সংযোগ নেই");
    last = connected;
  }
  delay(50);
}
