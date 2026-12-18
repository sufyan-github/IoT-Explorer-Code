// অধ্যায় ৫৫ · অনুশীলন B1 – লাল LED-এ SOS (··· ––– ···)
// সংযোগ: লাল LED → ২২০ Ω → GPIO 25
const int LED = 25;
const int DOT = 200;                    // এক বিন্দু, মিলিসেকেন্ডে

void flash(int ms) {                    // একবার জ্বলে নেভা, তারপর এক বিন্দুর বিরতি
  digitalWrite(LED, HIGH); delay(ms);
  digitalWrite(LED, LOW);  delay(DOT);
}

void letter(int n, int ms) {            // একই চিহ্ন n বার
  for (int i = 0; i < n; i++) flash(ms);
  delay(DOT * 2);                       // অক্ষরের মাঝে মোট ৩ বিন্দু
}

void setup() { pinMode(LED, OUTPUT); }

void loop() {
  letter(3, DOT);                       // S
  letter(3, DOT * 3);                   // O (ড্যাশ = ৩ বিন্দু)
  letter(3, DOT);                       // S
  delay(DOT * 7);                       // শব্দের পরে ৭ বিন্দু
}
