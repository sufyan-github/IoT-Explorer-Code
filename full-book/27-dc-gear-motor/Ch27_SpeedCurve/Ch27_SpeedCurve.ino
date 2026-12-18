// অধ্যায় ২৭ – গতি-রেখা: প্রতিটি ডিউটিতে RPM মেপে সারণি (Serial Plotter-এও দেখা যায়)
// সংযোগ: Ch27_Tachometer-এর মতো · Serial Monitor: 115200 baud
const int ENA = 32, IN1 = 33, IN2 = 25, IR_PIN = 36;
const int MARKS = 4;
const float V_MOTOR_MAX = 5.2;      // ৭.২ V প্যাক − L298N-এর ~২ V
const float WHEEL_CM = 6.5;         // P10 রোবটের চাকার ব্যাস (সেমি)

int readIrStable() {
  while (true) {
    int a = digitalRead(IR_PIN);
    delay(2);
    if (a == digitalRead(IR_PIN)) return a;
  }
}

int countMarks(unsigned long ms) {  // ms সময় ধরে কয়টি দাগ গেল
  int n = 0, last = HIGH;
  unsigned long t0 = millis();
  while (millis() - t0 < ms) {
    int s = readIrStable();
    if (last == HIGH && s == LOW) n++;
    last = s;
  }
  return n;
}

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(IR_PIN, INPUT);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  Serial.println("ডিউটি,গড়_ভোল্ট,RPM,চাকার_গতি_সেমি_প্রতি_সেকেন্ড");
  for (int d = 255; d >= 45; d -= 15) {           // ওপর থেকে নামি: চালু থাকা অবস্থায় মাপা সহজ
    analogWrite(ENA, d);
    delay(1500);                                  // গতি স্থির হতে দাও
    int n = countMarks(4000);                     // ৪ সেকেন্ড গুনি
    float rpm = n / (float)MARKS * 15.0;          // ৪ s-এ পাক × ১৫ = প্রতি মিনিটে
    float v = V_MOTOR_MAX * d / 255.0;
    float cms = rpm / 60.0 * 3.1416 * WHEEL_CM;   // প্রতি সেকেন্ডে পাক × পরিধি
    Serial.printf("%d,%.2f,%.0f,%.1f\n", d, v, rpm, cms);
  }
  analogWrite(ENA, 0);
  Serial.println("শেষ। সংখ্যাগুলো খাতায় বা স্প্রেডশিটে তুলে রেখাচিত্র আঁকো।");
}

void loop() {}
