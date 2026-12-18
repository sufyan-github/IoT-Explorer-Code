// অধ্যায় ৫৫ · পরীক্ষণ ৩ আর ৮ – আলো মাপা; "p" লিখলে LED-এর PWM ধাপে ধাপে
// সংযোগ: LDR AO → 34 · সবুজ LED → ২২০ Ω → 26 (পরীক্ষণ ৮-এ LDR-এর মুখোমুখি)
const int LDR = 34, LED = 26;

int readLight() {                           // ৩২ বার গড়
  long s = 0;
  for (int i = 0; i < 32; i++) s += analogRead(LDR);
  return s / 32;
}

void setup() {
  Serial.begin(115200);
  ledcAttach(LED, 5000, 8);
  ledcWrite(LED, 0);
  Serial.println("light_raw (প্রতি সেকেন্ডে) · p = PWM সারণি");
}

void loop() {
  if (Serial.available() && Serial.read() == 'p') {
    Serial.println("duty,light_raw");
    for (int d = 0; d <= 255; d += 15) {
      ledcWrite(LED, d);
      delay(400);                            // LDR ধীরে সাড়া দেয়
      Serial.printf("%d,%d\n", d, readLight());
    }
    ledcWrite(LED, 0);
  }
  Serial.printf("%d\n", readLight());
  delay(1000);
}
