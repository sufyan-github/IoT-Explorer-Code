// অধ্যায় ২৬ – PWM দিয়ে গতি: ধীরে বাড়ানো-কমানো, আর "কখন ঘোরা শুরু" খোঁজা
// সংযোগ: Ch26_OneMotor-এর মতো · Serial Monitor: 115200 baud
const int ENA = 32, IN1 = 33, IN2 = 25;
const int MAX_DUTY = 255;           // ৯ V অ্যালকালাইন হলে 200
const float V_BATT = 7.2;           // ব্যাটারির ভোল্টেজ (৬ × ১.২ V NiMH)
const float V_DROP = 2.0;           // L298N-এর ভেতরে হারানো প্রায় ২ V

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);   // শুধু সামনের দিকে
  Serial.println("চাকা কখন ঘোরা শুরু করে, খেয়াল করো!");
}

void loop() {
  for (int d = 0; d <= MAX_DUTY; d += 15) {
    analogWrite(ENA, d);
    float vm = (V_BATT - V_DROP) * d / 255.0;        // মোটরের গড় ভোল্টেজ (আনুমানিক)
    Serial.printf("ডিউটি %3d/255 (%3d%%) · মোটরে গড়ে ≈ %.1f V\n", d, d * 100 / 255, vm);
    delay(800);
  }
  for (int d = MAX_DUTY; d >= 0; d -= 15) {
    analogWrite(ENA, d);
    delay(300);
  }
  analogWrite(ENA, 0);
  Serial.println("--- আবার ---");
  delay(2000);
}
