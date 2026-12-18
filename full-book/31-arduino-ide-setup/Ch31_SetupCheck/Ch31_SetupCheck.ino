// অধ্যায় ৩১ – সেটআপ-পরীক্ষা: কোন সংস্করণ দিয়ে কম্পাইল হলো, বোর্ড কী জানাচ্ছে
// সংযোগ: কোনো তার লাগবে না · Serial: 115200 (তারপর বোর্ডের EN বোতাম চাপো)
#include <esp_arduino_version.h>
const char* BOOK_CORE = "3.3.12";    // এই বইয়ের পরীক্ষিত সংস্করণ

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n===== সেটআপ-পরীক্ষা =====");
  Serial.printf("ESP32 Arduino core : %s (বইয়ে %s)\n",
                ESP_ARDUINO_VERSION_STR, BOOK_CORE);
  Serial.printf("ESP-IDF            : %s\n", esp_get_idf_version());
  Serial.printf("চিপ                : %s, রিভিশন %d, %d কোর\n",
                ESP.getChipModel(), ESP.getChipRevision(), ESP.getChipCores());
  Serial.printf("ফ্ল্যাশ             : %u MB\n", (unsigned)(ESP.getFlashChipSize() >> 20));
  Serial.printf("প্রোগ্রামের আকার    : %lu বাইট\n", (unsigned long)ESP.getSketchSize());
  Serial.printf("কম্পাইলের সময়      : %s %s\n", __DATE__, __TIME__);
  if (strcmp(ESP_ARDUINO_VERSION_STR, BOOK_CORE) == 0) Serial.println("ফল: হুবহু মিলেছে ✔");
  else if (ESP_ARDUINO_VERSION_MAJOR == 3) Serial.println("ফল: core 3.x, চলার কথা ✔");
  else Serial.println("ফল: পুরোনো core! Boards Manager থেকে 3.x বসাও ✘");
}

void loop() { }
