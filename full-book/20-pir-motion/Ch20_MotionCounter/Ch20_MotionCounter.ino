// অধ্যায় ২০ – কতবার গতি, আর কতক্ষণ ধরে ঘর ফাঁকা?
// সংযোগ: PIR OUT → GPIO 39 (VCC → VIN), সবুজ LED GPIO 26 (২২০ Ω দিয়ে)
const int PIR_PIN = 39;
const int GREEN_PIN = 26;
const unsigned long EMPTY_AFTER_MS = 30000;   // ৩০ সেকেন্ড গতি না থাকলে "ফাঁকা"

int lastState = LOW;
unsigned long events = 0;
unsigned long lastMotion = 0;
bool occupied = false;

int readPirStable() {
  while (true) {
    int a = digitalRead(PIR_PIN);
    delay(2);
    if (a == digitalRead(PIR_PIN)) return a;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(GREEN_PIN, OUTPUT);
  delay(60000);                               // স্থির হওয়ার সময়
}

void loop() {
  int state = readPirStable();
  if (state == HIGH) lastMotion = millis();
  if (state == HIGH && lastState == LOW) {    // LOW থেকে HIGH: নতুন একটি ঘটনা
    events++;
    Serial.printf("ঘটনা #%lu\n", events);
  }
  lastState = state;

  bool nowOccupied = (millis() - lastMotion) < EMPTY_AFTER_MS && lastMotion > 0;
  if (nowOccupied != occupied) {
    occupied = nowOccupied;
    Serial.println(occupied ? "ঘরে কেউ আছে" : "৩০ সেকেন্ড শান্ত: ঘর সম্ভবত ফাঁকা");
  }
  digitalWrite(GREEN_PIN, occupied);
  delay(100);
}
