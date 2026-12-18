// অধ্যায় ৩২ – শর্ত: আলোর মাত্রা অনুযায়ী তিন LED, আর বোতামে মোড বদল (if, else if, switch)
// সংযোগ: LDR AO → GPIO 34 · বোতাম GPIO 17 ↔ GND
//        লাল LED 25, সবুজ 26, হলুদ 27 (প্রতিটি ২২০ Ω দিয়ে GND) · Serial: 115200
const int LDR_PIN = 34, BUTTON_PIN = 17;
const int RED = 25, GREEN = 26, YELLOW = 27;
int mode = 0;                                   // ০ = বার-গ্রাফ, ১ = সতর্কবাতি, ২ = বন্ধ

void setLeds(bool r, bool g, bool y) {          // তিন LED একসঙ্গে
  digitalWrite(RED, r);
  digitalWrite(GREEN, g);
  digitalWrite(YELLOW, y);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(YELLOW, OUTPUT);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {         // বোতাম চাপা?
    delay(30);                                  // ছোট ডিবাউন্স
    while (digitalRead(BUTTON_PIN) == LOW) { }  // ছাড়ার অপেক্ষা
    mode = mode + 1;
    if (mode > 2) mode = 0;
  }

  int raw = analogRead(LDR_PIN);
  int light = 100 - raw * 100 / 4095;           // অন্ধকারে AO বেশি, তাই উল্টো (অধ্যায় ১৫)

  switch (mode) {
    case 0:                                     // বার-গ্রাফ: যত আলো, তত LED
      if (light > 66)      setLeds(true, true, true);
      else if (light > 33) setLeds(true, true, false);
      else if (light > 10) setLeds(true, false, false);
      else                 setLeds(false, false, false);
      break;
    case 1:                                     // সতর্কবাতি: কম, ঠিক, বেশি
      if (light < 20)                     setLeds(true, false, false);
      else if (light >= 20 && light <= 80) setLeds(false, true, false);
      else                                setLeds(false, false, true);
      break;
    default:                                    // অন্য যেকোনো মোড: সব বন্ধ
      setLeds(false, false, false);
  }

  Serial.printf("মোড %d · কাঁচা %4d · আলো %3d %%\n", mode, raw, light);
  delay(200);
}
