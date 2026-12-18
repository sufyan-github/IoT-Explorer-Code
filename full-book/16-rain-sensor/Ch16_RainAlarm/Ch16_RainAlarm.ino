// অধ্যায় ১৬ – বৃষ্টি এলেই সংকেত (DO পিন)
// সংযোগ: VCC → 3V3, GND → GND, DO → GPIO 35 (AO-এর তারটি খুলে DO-তে)
//        GPIO 25 → ২২০ Ω → লাল LED → GND
const int DO_PIN  = 35;
const int LED_PIN = 25;

bool raining = false;

void setup() {
  Serial.begin(115200);
  pinMode(DO_PIN, INPUT);      // মডিউলে পুল-আপ আছে
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  bool wetNow = (digitalRead(DO_PIN) == LOW);   // পানি সীমা পেরোলে DO = LOW

  if (wetNow && !raining)  Serial.println("বৃষ্টি শুরু! কাপড় তোলো!");
  if (!wetNow && raining)  Serial.println("বৃষ্টি থেমেছে / বোর্ড শুকিয়েছে");
  raining = wetNow;

  if (raining) {                                // বৃষ্টিতে LED মিটমিট করবে
    digitalWrite(LED_PIN, HIGH); delay(150);
    digitalWrite(LED_PIN, LOW);  delay(150);
  } else {
    digitalWrite(LED_PIN, LOW);
    delay(300);
  }
}
