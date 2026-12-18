// অধ্যায় ৫৫ · অনুশীলন B6 – রাতের বাতি: অন্ধকারে জ্বলে, ফাঁক রেখে নেভে
// সংযোগ: LDR AO → 34 · সবুজ LED → ২২০ Ω → 26
const int LDR = 34, LAMP = 26;
const int DARK = 4095, BRIGHT = 300;
const int ON_BELOW = 30, OFF_ABOVE = 40;     // ৩০%-এর কমে জ্বলে, ৪০%-এর বেশিতে নেভে
bool lampOn = false;

void setup() { Serial.begin(115200); pinMode(LAMP, OUTPUT); }

void loop() {
  int pct = constrain(map(analogRead(LDR), DARK, BRIGHT, 0, 100), 0, 100);
  if (!lampOn && pct < ON_BELOW) lampOn = true;
  else if (lampOn && pct > OFF_ABOVE) lampOn = false;   // মাঝে কিছু বদলায় না
  digitalWrite(LAMP, lampOn);
  Serial.printf("আলো %d%% · বাতি %s\n", pct, lampOn ? "জ্বলছে" : "নেভা");
  delay(500);
}
