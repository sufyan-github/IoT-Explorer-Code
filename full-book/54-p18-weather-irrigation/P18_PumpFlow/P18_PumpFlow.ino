// প্রকল্প P18 (অধ্যায় ৫৪) – পাম্প আর মাটি চেনানো
// মাপি: সেকেন্ডে কত মিলি পানি, শুকনো মাটির মান, ভেজা মাটির মান
// সংযোগ: রিলে IN → 23 (COM–NO-তে পাম্প, আলাদা ৫ V)
//        মাটির AO → 32, VCC → 14 · বোতাম 17 ↔ GND
// Serial 115200: বোতাম চাপলে পাম্প ঠিক ১০ s চলে
//   m180 = কাপে ১৮০ মিলি পেলাম · d = এখন শুকনো · w = এখন ভেজা
#include <Preferences.h>

const int RELAY = 23, SOIL = 32, SOIL_PWR = 14, BUTTON = 17;
const unsigned long RUN_MS = 10000;          // মাপার জন্য ঠিক ১০ সেকেন্ড
Preferences prefs;
float flowMlS;                               // মিলি প্রতি সেকেন্ড
int soilDry, soilWet;                        // কাঁচা মান: শুকনো বেশি, ভেজা কম

int readSoil() {                             // মাপার মুহূর্তে চালু, ১৬ বারের গড়
  digitalWrite(SOIL_PWR, HIGH); delay(20);
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogRead(SOIL);
  digitalWrite(SOIL_PWR, LOW);
  return s / 16;
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY, OUTPUT); digitalWrite(RELAY, LOW);   // HIGH = চালু
  pinMode(SOIL_PWR, OUTPUT); digitalWrite(SOIL_PWR, LOW);
  pinMode(BUTTON, INPUT_PULLUP);
  prefs.begin("p18", false);
  flowMlS = prefs.getFloat("flow", 25);
  soilDry = prefs.getInt("dry", 3200);
  soilWet = prefs.getInt("wet", 1300);
  Serial.printf("প্রবাহ %.1f মিলি/s · শুকনো %d · ভেজা %d\n",
                flowMlS, soilDry, soilWet);
}

void loop() {
  if (digitalRead(BUTTON) == LOW) {          // বোতাম: পাম্প ১০ s
    Serial.println("পাম্প চলছে ১০ s… নল কাপে রাখো");
    digitalWrite(RELAY, HIGH); delay(RUN_MS); digitalWrite(RELAY, LOW);
    Serial.println("থামল। কাপের পানি মেপে লেখো, যেমন m180");
    while (digitalRead(BUTTON) == LOW) delay(10);
  }
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'm') {
      float ml = Serial.parseFloat();
      if (ml > 5 && ml < 2000) {
        flowMlS = ml / (RUN_MS / 1000.0);
        prefs.putFloat("flow", flowMlS);
      }
      Serial.printf("প্রবাহ: %.1f মিলি/s (ঘণ্টায় ~%.0f লিটার)\n",
                    flowMlS, flowMlS * 3.6);
    } else if (c == 'd') { soilDry = readSoil(); prefs.putInt("dry", soilDry); }
    else if (c == 'w') { soilWet = readSoil(); prefs.putInt("wet", soilWet); }
    while (Serial.available()) Serial.read();
  }
  static unsigned long t = 0;
  if (millis() - t >= 2000) {
    t = millis();
    int raw = readSoil();
    int pct = constrain(map(raw, soilDry, soilWet, 0, 100), 0, 100);
    Serial.printf("মাটি %d → %d%% (শুকনো %d, ভেজা %d)\n",
                  raw, pct, soilDry, soilWet);
  }
}
