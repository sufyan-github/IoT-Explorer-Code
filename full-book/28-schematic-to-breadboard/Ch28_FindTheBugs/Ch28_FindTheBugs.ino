// অধ্যায় ২৮ – বাগ খোঁজো! এই প্রোগ্রাম কম্পাইল হয়, কিন্তু ঠিকমতো কাজ করে না।
// চাওয়া আচরণ: বোতাম (GPIO 17) চেপে ধরলে লাল LED (GPIO 25) জ্বলবে, ছেড়ে দিলে নিভবে;
//              আর সবুজ LED (GPIO 26) প্রতি আধা সেকেন্ডে মিটমিট করবে।
// সংকেত: মোট তিনটি ভুল আছে। কোডের প্রতিটি লাইন স্কিম্যাটিকের সঙ্গে মেলাও।
const int RED_PIN = 25;
const int GREEN_PIN = 27;
const int BUTTON_PIN = 17;

void setup() {
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == HIGH) {
    digitalWrite(RED_PIN, HIGH);
  } else {
    digitalWrite(RED_PIN, LOW);
  }
  digitalWrite(GREEN_PIN, (millis() / 500) % 2);
}
