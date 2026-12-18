// অধ্যায় ৪ – ADC দেখো: GPIO 34-এর অ্যানালগ মান পড়া
// বোর্ড: "ESP32 Dev Module" · Serial Monitor: 115200 baud
const int SENSE_PIN = 34;       // ADC1-এর একটি পিন (শুধু ইনপুট)

void setup() {
  Serial.begin(115200);         // কম্পিউটারের সঙ্গে কথা বলা শুরু
}

void loop() {
  int raw = analogRead(SENSE_PIN);                // ০ থেকে ৪০৯৫-এর মধ্যে একটি সংখ্যা
  int mv  = analogReadMilliVolts(SENSE_PIN);      // ক্যালিব্রেট করা মান, মিলিভোল্টে
  Serial.print("raw = ");
  Serial.print(raw);
  Serial.print("   millivolts = ");
  Serial.println(mv);
  delay(500);                                     // প্রতি আধা সেকেন্ডে একবার
}
