// অধ্যায় ২৬ – L298N দিয়ে একটি মোটর: সামনে, ব্রেক, পেছনে, গড়িয়ে থামা
// সংযোগ: ENA → GPIO 32 (জাম্পার খুলে), IN1 → 33, IN2 → 25 · L298N GND ↔ ESP32 GND
//        মোটর OUT1–OUT2-এ · ব্যাটারি (৬×AA) + → L298N "12V", − → GND · 5V-EN জাম্পার লাগানো
const int ENA = 32, IN1 = 33, IN2 = 25;  // মাস্টার পিন-ম্যাপের রোবট-পিন
const int MAX_DUTY = 255;           // অ্যালকালাইন ৬×AA (৯ V) হলে 200 লেখো (অংশ ২৬.৮)

void motorA(int speed) {            // −MAX…+MAX; ০ = বিদ্যুৎ বন্ধ, গড়িয়ে থামে
  speed = constrain(speed, -MAX_DUTY, MAX_DUTY);
  digitalWrite(IN1, speed > 0 ? HIGH : LOW);
  digitalWrite(IN2, speed < 0 ? HIGH : LOW);
  analogWrite(ENA, abs(speed));     // PWM দিয়ে গতি (অধ্যায় ৪)
}

void brakeA() {                     // দুই প্রান্ত একসঙ্গে জুড়ে দ্রুত থামানো
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, 255);
}

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  motorA(0);                        // শুরুতে থেমে থাকো
  delay(1000);
}

void loop() {
  Serial.println("সামনে");        motorA(MAX_DUTY);  delay(2000);
  Serial.println("ব্রেক");         brakeA();          delay(1000);
  Serial.println("পেছনে");        motorA(-MAX_DUTY); delay(2000);
  Serial.println("গড়িয়ে থামা");   motorA(0);         delay(1500);
}
