// অধ্যায় ১৯ – HC-SR04 দিয়ে দূরত্ব মাপা
// সংযোগ: VCC → VIN (৫ V), GND → GND, TRIG → GPIO 18
//        ECHO → ১ kΩ → GPIO 19, আর GPIO 19 → ২ kΩ → GND (বিভাজক, অধ্যায় ১২)
const int TRIG_PIN = 18;
const int ECHO_PIN = 19;
const unsigned long TIMEOUT_US = 30000;   // প্রায় ৫ মিটার যাওয়া-আসার সময়; এর বেশি হলে "পাইনি"

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);           // অন্তত ১০ µs HIGH: মাপা শুরু
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, TIMEOUT_US);   // ECHO কত µs HIGH
  if (us == 0) return -1;                 // প্রতিধ্বনি আসেনি
  return us * 0.0343 / 2.0;               // শব্দ ০.০৩৪৩ সেমি/µs; যাওয়া-আসা তাই ÷ ২
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  float d = readDistanceCm();
  if (d < 0) Serial.println("প্রতিধ্বনি পাইনি (খুব দূরে বা নরম বস্তু)");
  else       Serial.printf("দূরত্ব: %.1f সেমি\n", d);
  delay(100);                             // ডেটাশিট: দুই মাপের মাঝে ৬০ ms-এর বেশি
}
