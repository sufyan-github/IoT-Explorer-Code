// অধ্যায় ৫৫ · অনুশীলন A1 – কতবার চালু হলো, আর মোট কত চাপ: বিদ্যুৎ গেলেও মনে থাকে
// সংযোগ: বোতাম 17 ↔ GND
#include <Preferences.h>
Preferences prefs;
const int BUTTON = 17;
uint32_t boots, presses;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON, INPUT_PULLUP);
  prefs.begin("ex-a1", false);
  boots = prefs.getUInt("boots", 0) + 1;      // আগের মান + এবার
  prefs.putUInt("boots", boots);
  presses = prefs.getUInt("presses", 0);
  Serial.printf("এটি %u নম্বর চালু · এ পর্যন্ত %u চাপ\n", boots, presses);
}

void loop() {
  static bool last = false;
  bool down = digitalRead(BUTTON) == LOW;
  if (down && !last) {
    presses++;
    prefs.putUInt("presses", presses);        // মানুষের চাপ কম, তাই প্রতিবার লেখা চলে
    Serial.printf("মোট চাপ %u\n", presses);
  }
  last = down;
  delay(30);
}
