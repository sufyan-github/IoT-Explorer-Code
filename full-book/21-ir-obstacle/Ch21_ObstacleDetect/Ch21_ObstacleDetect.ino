// অধ্যায় ২১ – IR বাধা সেন্সর: সামনে কিছু আছে কি?
// সংযোগ: মডিউল VCC → 3V3 (৫ V নয়), GND → GND, OUT → GPIO 36
//        GPIO 25 → ২২০ Ω → লাল LED → GND
const int IR_PIN  = 36;        // শুধু ইনপুট পিন (মাস্টার পিন-ম্যাপ)
const int LED_PIN = 25;

int lastState = -1;

int readIrStable() {           // এরাটা (অধ্যায় ৮): দুবার পড়ে মিললে তবে মানি
  while (true) {
    int a = digitalRead(IR_PIN);
    delay(2);
    if (a == digitalRead(IR_PIN)) return a;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT);      // মডিউলেই পুল-আপ আছে
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int state = readIrStable();
  bool blocked = (state == LOW);              // কিটের মডিউলে বাধা = LOW
  digitalWrite(LED_PIN, blocked);
  if (state != lastState) {
    Serial.println(blocked ? "সামনে বাধা!" : "পথ খোলা");
    lastState = state;
  }
  delay(20);
}
