// অধ্যায় ৫৫ · অনুশীলন B3 – বোতাম গোনা; প্রতি ৫ চাপে একটি বিপ
// সংযোগ: বোতাম GPIO 17 ↔ GND (ভেতরের পুল-আপ) · বাজার S → GPIO 16
const int BUTTON = 17, BUZZER = 16;
int count = 0;
bool lastDown = false;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  bool down = digitalRead(BUTTON) == LOW;    // চাপলে LOW
  if (down && !lastDown) {                   // শুধু "এইমাত্র চাপা" মুহূর্তে
    count++;
    Serial.printf("চাপ %d\n", count);
    if (count % 5 == 0) {
      digitalWrite(BUZZER, HIGH); delay(100); digitalWrite(BUZZER, LOW);
    }
  }
  lastDown = down;
  delay(30);                                 // সহজ ডিবাউন্স (অধ্যায় ১৪)
}
