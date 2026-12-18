// অধ্যায় ২৯ – ইন্টারাপ্ট দিয়ে বোতাম গোনা: ঝাঁকুনিসহ আর ঝাঁকুনি বাদ দিয়ে
// সংযোগ: বোতাম GPIO 17 ↔ GND (ভেতরের পুল-আপ) · Serial Monitor: 115200 baud
const int BUTTON_PIN = 17;
const unsigned long DEBOUNCE_US = 30000;   // ৩০ ms (মাইক্রোসেকেন্ডে)

volatile unsigned long rawEdges = 0;       // ISR আর loop দুজনেই ব্যবহার করে: volatile
volatile unsigned long presses = 0;
volatile unsigned long lastAccepted = 0;

void ARDUINO_ISR_ATTR onFall() {           // ইন্টারাপ্ট-ফাংশন: ছোট আর দ্রুত
  unsigned long now = micros();
  rawEdges = rawEdges + 1;                 // প্রতিটি HIGH→LOW, ঝাঁকুনিসহ
  if (now - lastAccepted > DEBOUNCE_US) {  // ৩০ ms-এর মধ্যে আগের চাপ নেই
    presses = presses + 1;
    lastAccepted = now;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onFall, FALLING);
  Serial.println("বোতাম চাপো। দুটি সংখ্যা তুলনা করো।");
}

void loop() {
  static unsigned long shownRaw = 0, shownPress = 0;
  noInterrupts();                          // দুটি মান একসঙ্গে, নিরাপদে কপি
  unsigned long r = rawEdges, p = presses;
  interrupts();
  if (r != shownRaw || p != shownPress) {
    Serial.printf("কাঁচা পতন: %lu · আসল চাপ: %lu · অতিরিক্ত (ঝাঁকুনি): %lu\n", r, p, r - p);
    shownRaw = r; shownPress = p;
  }
  delay(200);                              // loop ধীরে চললেও একটি চাপও হারায় না
}
