// অধ্যায় ১৬ – বৃষ্টি মাপার প্রোগ্রাম (AO পিন)
// সংযোগ: কন্ট্রোল বোর্ড VCC → 3V3 (৫ V নয়), GND → GND, AO → GPIO 35
//        বৃষ্টি-বোর্ডের দুই পিন → কন্ট্রোল বোর্ডের দুই পিন (যেকোনো দিকে)
const int RAIN_PIN = 35;       // ADC1-এর পিন (মাস্টার পিন-ম্যাপ)
const int SAMPLES = 16;

// নিজের সেন্সরে মেপে বসাও (১৬.৮ অনুচ্ছেদ)
int dryRaw = 4095;             // পুরো শুকনো বোর্ডে যে মান আসে
int wetRaw = 1200;             // বোর্ড ভালোভাবে ভেজালে যে মান আসে

int readAverage() {
  long sum = 0;
  for (int i = 0; i < SAMPLES; i++) {
    sum += analogRead(RAIN_PIN);
    delay(2);
  }
  return sum / SAMPLES;
}

void setup() {
  Serial.begin(115200);
  Serial.println("বৃষ্টি সেন্সর চালু");
}

void loop() {
  int raw = readAverage();
  int wet = constrain(map(raw, dryRaw, wetRaw, 0, 100), 0, 100);   // শুকনো ০, ভেজা ১০০

  const char *label;
  if (wet < 10)      label = "শুকনো";
  else if (wet < 40) label = "গুঁড়ি গুঁড়ি বৃষ্টি";
  else if (wet < 70) label = "বৃষ্টি";
  else               label = "জোর বৃষ্টি";

  Serial.printf("raw=%4d  ভেজা=%3d%%  %s\n", raw, wet, label);
  delay(1000);
}
