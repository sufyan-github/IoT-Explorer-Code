// অধ্যায় ৫৫ · অনুশীলন B5 – আলো কত শতাংশ, সঙ্গে # দিয়ে দণ্ড
// সংযোগ: LDR মডিউল AO → GPIO 34, VCC → 3V3, GND → GND
const int LDR = 34;
const int DARK = 4095, BRIGHT = 300;    // নিজের মডিউলে মেপে বসাও (অধ্যায় ১৫)

void setup() { Serial.begin(115200); }

void loop() {
  int raw = analogRead(LDR);            // এই মডিউলে আলো বাড়লে মান কমে
  int pct = constrain(map(raw, DARK, BRIGHT, 0, 100), 0, 100);
  Serial.printf("কাঁচা %4d · আলো %3d%% ", raw, pct);
  for (int i = 0; i < pct / 5; i++) Serial.print('#');
  Serial.println();
  delay(500);
}
