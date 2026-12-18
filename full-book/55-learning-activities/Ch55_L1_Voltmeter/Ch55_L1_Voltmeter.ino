// অধ্যায় ৫৫ · পরীক্ষণ ১–২ – দুই চ্যানেলের ভোল্টমিটার (GPIO 34 আর 35, মিলিভোল্টে)
// সংযোগ: যে বিন্দুর ভোল্টেজ মাপবে → 34 (বা 35); সব GND এক। ৩.৩ V-এর বেশি কখনো নয়!
const int CH_A = 34, CH_B = 35;

int readMv(int pin) {                       // ৬৪ বার পড়ে গড় (অধ্যায় ৩০)
  long s = 0;
  for (int i = 0; i < 64; i++) s += analogReadMilliVolts(pin);
  return s / 64;
}

void setup() {
  Serial.begin(115200);
  Serial.println("A_mV,B_mV,A_minus_B_mV");
}

void loop() {
  int a = readMv(CH_A), b = readMv(CH_B);
  Serial.printf("%d,%d,%d\n", a, b, a - b);
  delay(1000);
}
