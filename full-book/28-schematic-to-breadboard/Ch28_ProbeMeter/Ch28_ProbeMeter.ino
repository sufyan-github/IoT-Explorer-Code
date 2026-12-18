// অধ্যায় ২৮ – ESP32 দিয়ে বানানো ছোট্ট ভোল্টমিটার (০.৩–৬ V)
// সংযোগ: প্রোব-তার → ১০ kΩ → GPIO 34 → ১০ kΩ → GND (বিভাজক: পিনে আসে অর্ধেক)
//        মাপার সময় সার্কিটের GND আর ESP32-এর GND একই হতে হবে · ৬ V-এর বেশি কখনো নয়!
const int PROBE_PIN = 34;           // শুধু-ইনপুট পিন (অধ্যায় ৮)
const float DIVIDER = 2.0;          // দুটি সমান রোধ: আসল ভোল্টেজ = পিনের × ২

void setup() {
  Serial.begin(115200);
  Serial.println("প্রোব যে বিন্দুতে ছোঁয়াবে, তার ভোল্টেজ দেখাবে।");
}

void loop() {
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogReadMilliVolts(PROBE_PIN);   // ১৬ বার গড়
  float v = sum / 16.0 / 1000.0 * DIVIDER;
  if (v < 0.3)      Serial.println("≈ ০ V (০.৩ V-এর নিচে ঠিকমতো মাপা যায় না)");
  else if (v > 6.0) Serial.println("সীমার বাইরে! প্রোব এখনই সরাও");
  else              Serial.printf("ভোল্টেজ ≈ %.2f V\n", v);
  delay(400);
}
