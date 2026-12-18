// প্রকল্প P6 (অধ্যায় ৪১) – উৎস-পরীক্ষা: কোন জিনিস বাতাস কতটা বদলায়? (CSV)
// সংযোগ: MQ-135 VCC → VIN, AO → ১০ kΩ/১০ kΩ বিভাজক → 33 · DHT11 → 4
// Serial Monitor-এ একটি শব্দ লিখে Enter: পরের সারিগুলোতে সেই নাম (যেমন coil, window)
#include <DHT.h>

const int GAS_PIN = 33;
const float VC = 5.0, DIVIDER = 2.0;
const unsigned long WARMUP_MS = 180000;
DHT dht(4, DHT11);
float r0Factor = 0;
String label = "start";

float rsFactor() {                         // P06_AirMonitor-এর মতোই
  long mv = 0;
  for (int i = 0; i < 32; i++) mv += analogReadMilliVolts(GAS_PIN);
  float v = max((mv / 32.0f) / 1000.0f * DIVIDER, 0.05f);
  return (VC - v) / v;
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("৩ মিনিট গরম হচ্ছে; জানালা খোলা, পরিষ্কার বাতাসে রাখো...");
  delay(WARMUP_MS);
  float sum = 0;
  for (int i = 0; i < 20; i++) { sum += rsFactor(); delay(500); }
  r0Factor = sum / 20;                     // এই মুহূর্তের বাতাস = ১
  Serial.println("seconds,ratio,tempC,hum,label");
}

void loop() {
  if (Serial.available()) {                // নতুন নাম
    label = Serial.readStringUntil('\n');
    label.trim();
  }
  Serial.printf("%lu,%.3f,%.1f,%.0f,%s\n", millis() / 1000, rsFactor() / r0Factor,
                dht.readTemperature(), dht.readHumidity(), label.c_str());
  delay(2000);
}
