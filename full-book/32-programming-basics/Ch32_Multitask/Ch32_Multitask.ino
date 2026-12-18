// অধ্যায় ৩২ – নিজের ফাংশন আর millis(): delay ছাড়া একসঙ্গে তিনটি কাজ
// সংযোগ: লাল LED 25, সবুজ 26, হলুদ 27 (প্রতিটি ২২০ Ω) · বোতাম GPIO 17 ↔ GND
//        LDR AO → GPIO 34 · Serial: 115200
const int RED = 25, GREEN = 26, YELLOW = 27, BUTTON_PIN = 17, LDR_PIN = 34;
bool redOn = false, greenOn = false, yellowOn = false;
unsigned long lastRed = 0, lastGreen = 0, lastPrint = 0;   // millis() রাখতে

// সময় হয়েছে কি? হলে সময়টি মনে রেখে true ফেরত দেয়
bool timeFor(unsigned long &last, unsigned long period) {
  unsigned long now = millis();
  if (now - last >= period) { last = now; return true; }
  return false;
}

// বোতাম "এইমাত্র চাপা হলো" কি না (ডিবাউন্সসহ, অপেক্ষা ছাড়া)
bool justPressed() {
  static int stable = HIGH, lastRead = HIGH;   // static: ফাংশন শেষ হলেও মান থাকে
  static unsigned long tChange = 0;
  int r = digitalRead(BUTTON_PIN);
  if (r != lastRead) { lastRead = r; tChange = millis(); }
  if (millis() - tChange > 30 && r != stable) {
    stable = r;
    return stable == LOW;                     // HIGH→LOW = নতুন চাপ
  }
  return false;
}

// আলো শতাংশে: একটি মান ফেরত দেওয়া ফাংশন
int lightPercent() {
  return 100 - analogRead(LDR_PIN) * 100 / 4095;
}

void setup() {
  Serial.begin(115200);
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  if (timeFor(lastRed, 500)) {                // কাজ ১: লাল প্রতি ৫০০ ms
    redOn = !redOn;
    digitalWrite(RED, redOn);
  }
  if (timeFor(lastGreen, 170)) {              // কাজ ২: সবুজ প্রতি ১৭০ ms
    greenOn = !greenOn;
    digitalWrite(GREEN, greenOn);
  }
  if (justPressed()) {                        // কাজ ৩: বোতামে হলুদ চালু/বন্ধ
    yellowOn = !yellowOn;
    digitalWrite(YELLOW, yellowOn);
  }
  if (timeFor(lastPrint, 1000)) {             // প্রতি সেকেন্ডে একবার খবর
    Serial.printf("%lu ms · আলো %d %% · হলুদ %s\n",
                  millis(), lightPercent(), yellowOn ? "চালু" : "বন্ধ");
  }
}
