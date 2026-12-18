// অধ্যায় ৫৫ · অনুশীলন I2 – পথচারী পারাপার: অবস্থা-যন্ত্র (state machine)
// সংযোগ: লাল 25, সবুজ 26, হলুদ 27 · বোতাম 17 ↔ GND · বাজার 16
const int RED = 25, GREEN = 26, YELLOW = 27, BUTTON = 17, BUZZER = 16;
enum Phase { CARS_GO, CHANGING, WALK, WAIT_AGAIN };
Phase phase = CARS_GO;
unsigned long since = 0;
bool asked = false;

void enter(Phase p) { phase = p; since = millis(); Serial.printf("অবস্থা %d\n", p); }

void setup() {
  Serial.begin(115200);
  int outs[] = {RED, GREEN, YELLOW, BUZZER};
  for (int p : outs) pinMode(p, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
}

void loop() {
  unsigned long t = millis() - since;
  if (digitalRead(BUTTON) == LOW) asked = true;   // যেকোনো সময় চাপ মনে রাখো
  switch (phase) {
    case CARS_GO:    if (asked) enter(CHANGING); break;
    case CHANGING:   if (t >= 2000) enter(WALK); break;
    case WALK:       if (t >= 6000) { asked = false; enter(WAIT_AGAIN); } break;
    case WAIT_AGAIN: if (t >= 10000) enter(CARS_GO); break;   // গাড়ির ন্যূনতম সময়
  }
  digitalWrite(GREEN, phase == CARS_GO || phase == WAIT_AGAIN);
  digitalWrite(YELLOW, phase == CHANGING);
  digitalWrite(RED, phase == WALK);
  digitalWrite(BUZZER, phase == WALK && (t % 1000) < 60);   // পারাপারে টিক টিক
}
