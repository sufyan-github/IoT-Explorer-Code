// অধ্যায় ২১ – সামনে দিয়ে কয়টি জিনিস গেল? (কনভেয়র বা দরজার গণক)
// সংযোগ: IR OUT → GPIO 36 (VCC → 3V3), সবুজ LED GPIO 26 (২২০ Ω দিয়ে)
const int IR_PIN = 36;
const int GREEN_PIN = 26;
const unsigned long MIN_GAP_MS = 150;   // এর চেয়ে কাছাকাছি দুটি বাধাকে একটিই ধরি

unsigned long count = 0;
unsigned long lastCountTime = 0;
int lastState = HIGH;

int readIrStable() {
  while (true) {
    int a = digitalRead(IR_PIN);
    delay(2);
    if (a == digitalRead(IR_PIN)) return a;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT);
  pinMode(GREEN_PIN, OUTPUT);
  Serial.println("গণক চালু: সেন্সরের সামনে দিয়ে জিনিস পার করো");
}

void loop() {
  int state = readIrStable();
  if (lastState == HIGH && state == LOW &&             // খোলা থেকে বাধা: একটি জিনিস এল
      millis() - lastCountTime > MIN_GAP_MS) {
    count++;
    lastCountTime = millis();
    Serial.printf("জিনিস #%lu\n", count);
    digitalWrite(GREEN_PIN, HIGH);                     // ছোট্ট ঝলক
    delay(80);
    digitalWrite(GREEN_PIN, LOW);
  }
  lastState = state;
  delay(5);
}
