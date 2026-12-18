// অধ্যায় ১৫ – LDR মডিউলের DO পিন: আলো আছে, না নেই?
// সংযোগ: VCC → 3V3, GND → GND, DO → GPIO 34 (AO-এর তারটি খুলে DO-তে লাগাও)
// নীল পটেনশিওমিটার ঘুরিয়ে কোন আলোয় অবস্থা বদলাবে তা ঠিক করো
const int DO_PIN = 34;

int lastState = -1;

void setup() {
  Serial.begin(115200);
  pinMode(DO_PIN, INPUT);       // মডিউলেই পুল-আপ রোধ আছে
}

void loop() {
  int state = digitalRead(DO_PIN);
  if (state != lastState) {     // অবস্থা বদলালেই শুধু লিখি
    if (state == LOW) Serial.println("আলো আছে (DO = LOW, মডিউলের DO-LED জ্বলছে)");
    else              Serial.println("অন্ধকার (DO = HIGH)");
    lastState = state;
  }
  delay(50);
}
