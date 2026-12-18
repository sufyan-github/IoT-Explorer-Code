// অধ্যায় ১৩ – RGB রং-মিশ্রণ: Serial Monitor-এ তিনটি সংখ্যা লিখে যেকোনো রং
// সংযোগ (কমন-ক্যাথোড RGB মডিউল): R → GPIO 25, G → GPIO 26, B → GPIO 27, − → GND
// Serial Monitor: 115200 baud, "Newline" · উদাহরণ: 255 0 0 (লাল), 255 255 0 (হলুদ)
const int R_PIN = 25, G_PIN = 26, B_PIN = 27;
const bool COMMON_ANODE = false;   // কমন-অ্যানোড LED হলে true করো (সাধারণ পিন 3V3-এ)

void setColor(int r, int g, int b) {
  r = constrain(r, 0, 255); g = constrain(g, 0, 255); b = constrain(b, 0, 255);
  if (COMMON_ANODE) { r = 255 - r; g = 255 - g; b = 255 - b; }   // উল্টো যুক্তি
  analogWrite(R_PIN, r);           // PWM: ০ = বন্ধ, ২৫৫ = পূর্ণ (অধ্যায় ৪)
  analogWrite(G_PIN, g);
  analogWrite(B_PIN, b);
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);
  delay(1000);
  Serial.println("তিনটি সংখ্যা লেখো (০–২৫৫), যেমন: 0 255 255");
}

void loop() {
  if (Serial.available() > 0) {
    int r = Serial.parseInt();      // প্রথম সংখ্যা: লাল
    int g = Serial.parseInt();      // দ্বিতীয়: সবুজ
    int b = Serial.parseInt();      // তৃতীয়: নীল
    while (Serial.available() > 0) Serial.read();   // লাইনের বাকি অংশ ফেলে দাও
    setColor(r, g, b);
    Serial.printf("রং বসানো হলো: R=%d G=%d B=%d\n", r, g, b);
  }
}
