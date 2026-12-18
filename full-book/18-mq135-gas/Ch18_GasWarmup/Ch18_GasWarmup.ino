// অধ্যায় ১৮ – MQ-135 গরম হচ্ছে: কখন মান স্থির হলো?
// সংযোগ: মডিউল VCC → VIN (৫ V), GND → GND
//        AO → ১০ kΩ → GPIO 33, আর GPIO 33 → ১০ kΩ → GND (বিভাজক; DO কোথাও নয়)
const int GAS_PIN = 33;        // ADC1-এর পিন (মাস্টার পিন-ম্যাপ)
const float DIVIDER = 2.0;     // ১০ kΩ + ১০ kΩ: পিনে আসে অর্ধেক

float lastAvg = 0;

float sensorVolts() {          // AO-এর আসল ভোল্টেজ (বিভাজকের আগে)
  long mv = 0;
  for (int i = 0; i < 32; i++) mv += analogReadMilliVolts(GAS_PIN);
  return (mv / 32.0) / 1000.0 * DIVIDER;
}

void setup() {
  Serial.begin(115200);
  Serial.println("MQ-135 গরম হচ্ছে... প্রতি ১০ সেকেন্ডে মান দেখাব");
}

void loop() {
  float sum = 0;
  for (int s = 0; s < 10; s++) {         // ১০ সেকেন্ড ধরে প্রতি সেকেন্ডে একবার
    sum += sensorVolts();
    delay(1000);
  }
  float avg = sum / 10;
  float change = (lastAvg > 0) ? (avg - lastAvg) / lastAvg * 100.0 : 100.0;
  Serial.printf("%lu s: AO = %.3f V, আগের চেয়ে %+.1f%%", millis() / 1000, avg, change);
  if (fabs(change) < 1.0) Serial.print("  → প্রায় স্থির");
  Serial.println();
  lastAvg = avg;
}
