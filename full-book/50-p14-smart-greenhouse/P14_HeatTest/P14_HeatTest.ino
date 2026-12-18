// প্রকল্প P14 (অধ্যায় ৫০) – গরম-পরীক্ষা: বন্ধ বাক্সের ভেতরে রোদে কত গরম হয়
// সংযোগ: DHT11 → GPIO 4 (বাক্সের ভেতরে) · LDR AO → GPIO 34 (বাইরে) · বোতাম 17 ↔ GND
// Serial 115200: প্রতি ৩০ s এক সারি CSV; বোতাম চাপলে "ঘটনা" দাগ (ঢাকনা খোলা/বন্ধ)
#include <DHT.h>

const int LDR_PIN = 34, BUTTON_PIN = 17;
const unsigned long LOG_MS = 30000;
DHT dht(4, DHT11);
int marks = 0;                          // কতবার বোতাম চাপা হলো

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  dht.begin();
  Serial.println("minute,temp_c,rh_pct,light_pct,mark");
}

void loop() {
  static unsigned long tLog = 0;
  static bool lastBtn = HIGH;
  bool btn = digitalRead(BUTTON_PIN);
  if (lastBtn == HIGH && btn == LOW) {  // চাপার মুহূর্ত: দাগ দাও
    marks++;
    Serial.printf("# ঘটনা %d: %.1f মিনিটে\n", marks, millis() / 60000.0);
    delay(50);
  }
  lastBtn = btn;
  if (millis() - tLog >= LOG_MS) {
    tLog = millis();
    float t = dht.readTemperature(), h = dht.readHumidity();
    int light = 100 - analogRead(LDR_PIN) * 100 / 4095;   // অধ্যায় ১৫
    Serial.printf("%.1f,%.1f,%.0f,%d,%d\n", millis() / 60000.0, t, h, light, marks);
  }
}
