// প্রকল্প P1 – ধাপ ১: সব অংশ ঠিক আছে কি? (জোড়া লাগানোর পরের প্রথম পরীক্ষা)
// সংযোগ: অধ্যায় ৩৬-এর সারণি · Serial: 115200 · বোতাম চাপলে LED জ্বলে
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
const int DHT_PIN = 4, LDR_PIN = 34, RAIN_PIN = 35, RAIN_PWR = 14;
const int BUTTON_PIN = 17, ALERT_LED = 25;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT11);
bool oledOk = false;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(ALERT_LED, OUTPUT);
  pinMode(RAIN_PWR, OUTPUT);
  dht.begin();
  Wire.begin(21, 22);
  Wire.beginTransmission(0x3C);                  // OLED আছে কি? (অধ্যায় ২২)
  oledOk = (Wire.endTransmission() == 0);
  if (oledOk) {
    oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    oled.setTextColor(SSD1306_WHITE);
  }
  Serial.printf("\nOLED: %s\n", oledOk ? "পাওয়া গেছে ✔" : "নেই ✘ (SDA 21, SCL 22 দেখো)");
}

void loop() {
  float t = dht.readTemperature(), h = dht.readHumidity();
  int ldr = analogRead(LDR_PIN);
  digitalWrite(RAIN_PWR, HIGH); delay(50);
  int rain = analogRead(RAIN_PIN);
  digitalWrite(RAIN_PWR, LOW);
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  digitalWrite(ALERT_LED, pressed);              // বোতাম চাপলে LED
  String th = isnan(t) ? "সাড়া নেই ✘" : String(t, 1) + "C " + String(h, 0) + "%";
  Serial.printf("DHT11: %s  ·  LDR: %4d  ·  বৃষ্টি: %4d  ·  বোতাম: %s\n",
                th.c_str(),
                ldr, rain, pressed ? "চাপা" : "ছাড়া");
  if (oledOk) {
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.printf("DHT  %s\n", isnan(t) ? "ERROR" : th.c_str());
    oled.printf("LDR  %d\nRAIN %d\nBTN  %s\n", ldr, rain, pressed ? "DOWN" : "up");
    oled.display();
  }
  delay(2000);                                   // DHT11: ২ সেকেন্ড (অধ্যায় ১৪)
}
