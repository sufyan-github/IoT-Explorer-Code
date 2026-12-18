// অধ্যায় ৫৫ · অনুশীলন B4 – ট্রাফিক বাতি: সবুজ ৫ s → হলুদ ২ s → লাল ৫ s
// সংযোগ: লাল 25, সবুজ 26, হলুদ 27 (প্রতিটিতে ২২০ Ω)
const int RED = 25, GREEN = 26, YELLOW = 27;

void show(int pin, const char *name, int ms) {
  digitalWrite(RED, pin == RED);
  digitalWrite(GREEN, pin == GREEN);
  digitalWrite(YELLOW, pin == YELLOW);
  Serial.println(name);
  delay(ms);
}

void setup() {
  Serial.begin(115200);
  pinMode(RED, OUTPUT); pinMode(GREEN, OUTPUT); pinMode(YELLOW, OUTPUT);
}

void loop() {
  show(GREEN, "সবুজ: চলো", 5000);
  show(YELLOW, "হলুদ: থামার প্রস্তুতি", 2000);
  show(RED, "লাল: থামো", 5000);
}
