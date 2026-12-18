// অধ্যায় ১৪ – পুশ বোতাম: একবার চাপলে LED জ্বলে, আবার চাপলে নেভে (ডিবাউন্সসহ)
// সংযোগ: বোতামের এক পা → GPIO 17, আড়াআড়ি অন্য পা → GND (ভেতরের পুল-আপ)
//        লাল LED: GPIO 25 → ২২০ Ω → LED → GND · Serial Monitor: 115200 baud
const int BUTTON_PIN = 17;          // মাস্টার পিন-ম্যাপ
const int LED_PIN    = 25;
const unsigned long DEBOUNCE_MS = 30;   // ঝাঁকুনি থামার জন্য অপেক্ষা

bool ledOn = false;
int pressCount = 0;
int lastReading = HIGH;             // আগের পাঠ (না চাপলে HIGH)
int stableState = HIGH;             // ডিবাউন্সের পর স্থির অবস্থা
unsigned long lastChange = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // না চাপলে HIGH, চাপলে LOW
  pinMode(LED_PIN, OUTPUT);
  Serial.println("বোতাম চাপো…");
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastReading) {       // পাঠ বদলালে ঘড়ি নতুন করে শুরু
    lastChange = millis();
    lastReading = reading;
  }
  if (millis() - lastChange > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;            // ৩০ ms ধরে একই থাকলে তবেই বিশ্বাস
    if (stableState == LOW) {         // নতুন চাপ ধরা পড়ল
      ledOn = !ledOn;
      pressCount++;
      digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
      Serial.printf("চাপ নম্বর %d · LED %s\n", pressCount, ledOn ? "জ্বলছে" : "নিভে গেছে");
    }
  }
}
