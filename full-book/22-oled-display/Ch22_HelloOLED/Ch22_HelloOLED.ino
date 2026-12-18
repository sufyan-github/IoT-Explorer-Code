// অধ্যায় ২২ – OLED-এ লেখা আর আঁকা
// সংযোগ: OLED VCC → 3V3, GND → GND, SDA → GPIO 21, SCL → GPIO 22
// লাইব্রেরি: "Adafruit SSD1306" ও "Adafruit GFX Library" (Library Manager থেকে)
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int W = 128, H = 64;
Adafruit_SSD1306 display(W, H, &Wire, -1);     // -1: আলাদা রিসেট পিন নেই

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {   // ঠিকানা 0x3C (না হলে 0x3D চেষ্টা করো)
    Serial.println("OLED পাইনি!");
    while (true) delay(1000);
  }
  display.clearDisplay();                       // মেমরির ছবি মুছে ফেলা
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);                       // ৬×৮ পিক্সেলের অক্ষর
  display.setCursor(0, 0);
  display.println("IoT Explorer");
  display.setTextSize(2);                       // দ্বিগুণ বড়
  display.setCursor(0, 16);
  display.println("Hello!");
  display.drawRect(0, 40, 128, 24, SSD1306_WHITE);      // চারকোনা
  display.fillCircle(20, 52, 8, SSD1306_WHITE);         // ভরাট বৃত্ত
  display.drawLine(40, 44, 120, 60, SSD1306_WHITE);     // রেখা
  display.display();                            // এখনই পর্দায় পাঠাও
  delay(3000);
}

void loop() {                                   // ০ থেকে ১০০% অগ্রগতির দণ্ড
  for (int p = 0; p <= 100; p += 5) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.printf("Loading %d%%", p);
    display.drawRect(4, 30, 120, 14, SSD1306_WHITE);
    display.fillRect(6, 32, p * 116 / 100, 10, SSD1306_WHITE);
    display.display();
    delay(150);
  }
}
