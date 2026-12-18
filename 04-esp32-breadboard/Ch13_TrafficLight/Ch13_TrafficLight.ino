// অধ্যায় ১৩ – তিন LED-এর ট্রাফিক বাতি
// সংযোগ: GPIO 25 → ২২০ Ω → লাল LED → GND; GPIO 26 → ২২০ Ω → সবুজ LED → GND;
//        GPIO 27 → ২২০ Ω → হলুদ LED → GND   (প্রতিটি LED-এর লম্বা পা রেজিস্টরের দিকে)
// বোর্ড: "ESP32 Dev Module"
const int RED_PIN    = 25;   // মাস্টার পিন-ম্যাপ (অধ্যায় ৮)
const int GREEN_PIN  = 26;
const int YELLOW_PIN = 27;

void showOnly(int pin, unsigned long ms) {   // একটি LED জ্বালাও, বাকিগুলো নেভাও
  digitalWrite(RED_PIN,    pin == RED_PIN    ? HIGH : LOW);
  digitalWrite(GREEN_PIN,  pin == GREEN_PIN  ? HIGH : LOW);
  digitalWrite(YELLOW_PIN, pin == YELLOW_PIN ? HIGH : LOW);
  delay(ms);
}

void setup() {
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
}

void loop() {
  showOnly(RED_PIN, 3000);      // থামো
  showOnly(GREEN_PIN, 3000);    // চলো
  showOnly(YELLOW_PIN, 1000);   // সাবধান
}
