// অধ্যায় ২২ – I2C স্ক্যানার: তারে কোন কোন যন্ত্র আছে, ঠিকানা খোঁজো
// সংযোগ: OLED VCC → 3V3, GND → GND, SDA → GPIO 21, SCL → GPIO 22
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);                    // SDA = 21, SCL = 22 (ESP32-এর স্বাভাবিক পিন)
  delay(500);
  Serial.println("I2C যন্ত্র খুঁজছি...");
  int found = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);        // এই ঠিকানায় "কেউ আছ?"
    if (Wire.endTransmission() == 0) {   // ০ মানে কেউ সাড়া দিয়েছে (ACK)
      Serial.printf("পাওয়া গেছে: 0x%02X\n", addr);
      found++;
    }
  }
  if (found == 0) Serial.println("কোনো যন্ত্র পাইনি: তার আর বিদ্যুৎ দেখো");
  else            Serial.printf("মোট %d টি যন্ত্র\n", found);
}

void loop() {}
