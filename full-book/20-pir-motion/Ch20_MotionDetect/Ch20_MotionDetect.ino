// অধ্যায় ২০ – PIR দিয়ে গতি শনাক্ত করা
// সংযোগ: HC-SR501 VCC → VIN (৫ V), GND → GND, OUT → GPIO 39 (OUT নিজেই ৩.৩ V দেয়)
//        GPIO 25 → ২২০ Ω → লাল LED → GND
const int PIR_PIN = 39;        // শুধু ইনপুট পিন (মাস্টার পিন-ম্যাপ)
const int LED_PIN = 25;

int lastState = LOW;

int readPirStable() {          // এরাটা (অধ্যায় ৮): দুবার পড়ে দুবারই এক মান হলে তবে মানি
  while (true) {
    int a = digitalRead(PIR_PIN);
    delay(2);
    int b = digitalRead(PIR_PIN);
    if (a == b) return a;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("PIR স্থির হচ্ছে, ৬০ সেকেন্ড নড়াচড়া কোরো না...");
  delay(60000);                // ডেটাশিট/গাইড: চালুর পর প্রায় ৩০–৬০ সেকেন্ড
  Serial.println("তৈরি!");
}

void loop() {
  int state = readPirStable();
  digitalWrite(LED_PIN, state);
  if (state != lastState) {
    if (state == HIGH) Serial.printf("%lu সে.: গতি পাওয়া গেছে!\n", millis() / 1000);
    else               Serial.printf("%lu সে.: শান্ত\n", millis() / 1000);
    lastState = state;
  }
  delay(50);
}
