// অধ্যায় ২৯ – রোধ বদলে LED-এর প্রবাহ মাপো (ESP32 নিজেই অ্যামিটার)
// সংযোগ: GPIO 25 → লাল LED (+) → LED (−) → R → GND   (রোধ এবার নিচের দিকে)
//        GPIO 35 → LED (−) আর R-এর মাঝের সারি (রোধের ওপরের ভোল্টেজ)
//        GPIO 34 → অধ্যায় ২৮-এর প্রোব: GPIO 25-এর সারি → ১০ kΩ → GPIO 34 → ১০ kΩ → GND
//        Serial Monitor: 115200, "Newline" — যে রোধ লাগিয়েছ, তার মান লেখো (220, 330, 1000 …)
const int LED_PIN = 25, PIN_PROBE = 34, R_PIN = 35;
float rOhm = 220;                   // শুরুতে ২২০ Ω ধরে নিই

int avgMv(int pin) {                // ১৬ বার পড়ে গড় (মিলিভোল্ট)
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogReadMilliVolts(pin);
  return s / 16;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);      // LED জ্বালিয়ে রাখি
  Serial.println("রোধ বদলালে তার মান (Ω) লিখে Enter চাপো।");
}

void loop() {
  if (Serial.available()) {
    float v = Serial.readStringUntil('\n').toFloat();
    if (v > 0) rOhm = v;
  }
  float vPin = avgMv(PIN_PROBE) * 2 / 1000.0;  // বিভাজক অর্ধেক করে, তাই × ২
  float vR   = avgMv(R_PIN) / 1000.0;          // রোধের ওপর (অন্য মাথা GND)
  float vLed = vPin - vR;                      // বাকিটা LED-এর ওপর
  float mA   = vR / rOhm * 1000.0;             // ওহমের সূত্র: I = V ÷ R
  float pR   = vR * mA;                        // রোধের শক্তি (mW) = V × I
  Serial.printf("R %.0fΩ · পিন %.2fV · LED %.2fV · রোধে %.2fV · %.1f mA · %.1f mW\n",
                rOhm, vPin, vLed, vR, mA, pR);
  delay(1000);
}
