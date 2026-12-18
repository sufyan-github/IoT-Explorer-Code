// অধ্যায় ১১ – কম্পিউটার ছাড়াই চলে: কতবার চালু হলো গুনে রাখা
// কোনো তার লাগবে না · প্রথমে কম্পিউটার থেকে আপলোড, পরে ৫ V অ্যাডাপ্টারে চালাও
// প্রতিবার চালু হলে সংখ্যাটি ফ্ল্যাশে জমা হয়; LED তত বার জ্বলে-নেভে (সর্বোচ্চ ১০)
#include <Preferences.h>

const int LED_PIN = 2;
Preferences prefs;

void blinkTimes(int n) {
  for (int i = 0; i < n; i++) {
    digitalWrite(LED_PIN, HIGH); delay(250);
    digitalWrite(LED_PIN, LOW);  delay(250);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  prefs.begin("kit", false);                 // ফ্ল্যাশে "kit" নামের খাতা খোলো
  unsigned int boots = prefs.getUInt("boots", 0) + 1;
  prefs.putUInt("boots", boots);             // নতুন সংখ্যা লিখে রাখো
  prefs.end();
  delay(1000);
  Serial.printf("এই বোর্ড এখন পর্যন্ত %u বার চালু হয়েছে\n", boots);
  blinkTimes(boots > 10 ? 10 : boots);       // সংখ্যাটি LED দিয়ে দেখাও
}

void loop() {
  digitalWrite(LED_PIN, HIGH); delay(50);    // "আমি চলছি" সংকেত: ছোট ঝলক
  digitalWrite(LED_PIN, LOW);  delay(2950);
}
