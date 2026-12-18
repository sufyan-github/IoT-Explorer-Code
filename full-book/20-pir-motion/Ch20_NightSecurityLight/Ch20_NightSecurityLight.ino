// অধ্যায় ২০ – রাতের নিরাপত্তা বাতি: অন্ধকার আর গতি, দুটোই লাগবে
// সংযোগ: PIR OUT → GPIO 39 (VCC → VIN); LDR মডিউল AO → GPIO 34 (VCC → 3V3, অধ্যায় ১৫)
//        GPIO 25 → ২২০ Ω → LED → GND
const int PIR_PIN = 39, LDR_PIN = 34, LAMP_PIN = 25;
const int DARK_LEVEL = 2600;                 // অধ্যায় ১৫-এর মতো নিজের মান বসাও (অন্ধকারে বড়)
const unsigned long ON_TIME_MS = 20000;      // শেষ গতির পর ২০ সেকেন্ড জ্বলে থাকবে

unsigned long lastMotion = 0;
bool lampOn = false;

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
  pinMode(LAMP_PIN, OUTPUT);
  delay(60000);
}

void loop() {
  bool dark = analogRead(LDR_PIN) > DARK_LEVEL;
  bool motion = (readPirStable() == HIGH);

  if (motion && (dark || lampOn)) lastMotion = millis();   // বাতি জ্বলা অবস্থায় গতি এলে সময় বাড়ে
  bool shouldBeOn = (lastMotion > 0) && (millis() - lastMotion < ON_TIME_MS);

  if (shouldBeOn != lampOn) {
    lampOn = shouldBeOn;
    digitalWrite(LAMP_PIN, lampOn);
    Serial.println(lampOn ? "অন্ধকারে গতি: বাতি জ্বলল" : "২০ সেকেন্ড শান্ত: বাতি নিভল");
  }
  delay(100);
}
