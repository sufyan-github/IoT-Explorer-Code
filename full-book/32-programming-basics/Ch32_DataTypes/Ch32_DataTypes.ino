// অধ্যায় ৩২ – ডেটা টাইপ: কোনটি কত বড়, আর তিনটি ফাঁদ
// সংযোগ: কোনো তার লাগবে না · Serial: 115200 (খোলার পর EN চাপো)
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n--- ESP32-এ কোন টাইপ কত বাইট ---");
  Serial.printf("bool %u · char %u · int %u · long %u\n",
                sizeof(bool), sizeof(char), sizeof(int), sizeof(long));
  Serial.printf("float %u · double %u · unsigned long %u\n",
                sizeof(float), sizeof(double), sizeof(unsigned long));
  int maxInt = 2147483647;                  // int-এর সবচেয়ে বড় মান
  Serial.printf("int-এর সর্বোচ্চ: %d\n", maxInt);

  Serial.println("\n--- ফাঁদ ১: পূর্ণসংখ্যার ভাগ ---");
  int a = 7, b = 2;
  Serial.printf("7 / 2 = %d (দশমিক হারায়!)\n", a / b);
  Serial.printf("7 %% 2 = %d (ভাগশেষ)\n", a % b);
  Serial.printf("7 / 2.0 = %.1f\n", a / 2.0);

  Serial.println("\n--- ফাঁদ ২: সীমা পেরোলে ঘুরে আসে ---");
  uint8_t level = 255;                      // ০–২৫৫ ধরে (১ বাইট)
  level = level + 1;
  Serial.printf("255 + 1 = %u (uint8_t-এ)\n", level);

  Serial.println("\n--- ফাঁদ ৩: দশমিক পুরো নিখুঁত নয় ---");
  float x = 0;
  for (int i = 0; i < 10; i++) x = x + 0.1f;   // ০.১ দশবার যোগ
  Serial.printf("0.1 x 10 = %.9f\n", x);
  if (x == 1.0f) Serial.println("ঠিক ১!");
  else Serial.println("== দিয়ে float তুলনা কোরো না; পার্থক্য খুব ছোট কি না দেখো");
}

void loop() { }
