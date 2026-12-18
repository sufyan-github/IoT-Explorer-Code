// অধ্যায় ২৫ – রিলে: প্রতি ২ সেকেন্ডে চালু-বন্ধ (ক্লিক শোনো!)
// সংযোগ (কিটের ১-চ্যানেল মডিউল, জাম্পার H-এ): DC+ → VIN, DC− → GND, IN → GPIO 23
// ভার (নিরাপদ ৫ V): VIN → COM; NO → ৩৩০ Ω → লাল LED → GND; NC → ৩৩০ Ω → সবুজ LED → GND
const int RELAY_PIN = 23;           // মাস্টার পিন-ম্যাপ
const bool ACTIVE_HIGH = true;      // জাম্পার H = true; জাম্পার L হলে false লেখো

void relaySet(bool on) {            // "চালু/বন্ধ" থেকে পিনের HIGH/LOW
  digitalWrite(RELAY_PIN, (on == ACTIVE_HIGH) ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  relaySet(false);                  // শুরুতেই বন্ধ
  Serial.println("রিলে প্রস্তুত।");
}

void loop() {
  relaySet(true);
  Serial.println("ক্লিক! চালু: COM–NO যুক্ত, লাল LED জ্বলে");
  delay(2000);
  relaySet(false);
  Serial.println("ক্লিক! বন্ধ: COM–NC যুক্ত, সবুজ LED জ্বলে");
  delay(2000);
}
