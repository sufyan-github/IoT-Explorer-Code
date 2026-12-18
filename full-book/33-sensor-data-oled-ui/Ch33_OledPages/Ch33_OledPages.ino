// অধ্যায় ৩৩ – OLED-এ চার পাতা: আইকন, বাংলা শিরোনাম, বড় সংখ্যা; বোতামে পাতা বদল, ৩০ s পর ম্লান
// সংযোগ: OLED SDA 21, SCL 22 · DHT11 → GPIO 4 · LDR AO → 34 · মাটি VCC → 14, AO → 32
//        বোতাম GPIO 17 ↔ GND · oled_art.h একই ফোল্ডারে থাকতে হবে
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include "oled_art.h"                          // বাংলা শব্দ আর আইকনের বিটম্যাপ

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
DHT dht(4, DHT11);
const int LDR_PIN = 34, SOIL_PIN = 32, SOIL_PWR = 14, BUTTON_PIN = 17;
const int N_PAGES = 4;
int page = 0;
float tempC = NAN, hum = NAN, light = 0, soil = 0;
unsigned long tDht = 0, tLdr = 0, tSoil = 0, tDraw = 0, lastTouch = 0;
bool dimmed = false;

bool due(unsigned long &last, unsigned long period) {
  if (millis() - last >= period) { last = millis(); return true; }
  return false;
}

bool justPressed() {                           // অধ্যায় ৩২-এর অপেক্ষাহীন ডিবাউন্স
  static int stable = HIGH, lastRead = HIGH;
  static unsigned long tChange = 0;
  int r = digitalRead(BUTTON_PIN);
  if (r != lastRead) { lastRead = r; tChange = millis(); }
  if (millis() - tChange > 30 && r != stable) { stable = r; return stable == LOW; }
  return false;
}

void readSensors() {
  if (due(tLdr, 200)) light = 0.2 * (100 - analogRead(LDR_PIN) / 40.95) + 0.8 * light;
  if (due(tDht, 2000)) {
    float t = dht.readTemperature(), h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) { tempC = t; hum = h; }
  }
  if (due(tSoil, 10000)) {
    digitalWrite(SOIL_PWR, HIGH); delay(50);
    soil = constrain((analogRead(SOIL_PIN) - 3900) * 100.0 / (1500 - 3900), 0, 100);
    digitalWrite(SOIL_PWR, LOW);
  }
}

// একটি পাতা: বাঁয়ে আইকন, পাশে বাংলা শিরোনাম, নিচে বড় সংখ্যা আর একক
void drawPage(const uint8_t *icon, const uint8_t *word, int wordW,
              float value, const char *unit, int decimals) {
  oled.drawBitmap(0, 1, icon, 16, 16, SSD1306_WHITE);
  oled.drawBitmap(22, 0, word, wordW, 18, SSD1306_WHITE);
  oled.setTextSize(3);
  oled.setCursor(0, 26);
  if (isnan(value)) oled.print("--");
  else oled.print(value, decimals);
  oled.setTextSize(2);
  oled.print(unit);
}

void drawScreen() {
  oled.clearDisplay();                         // ১. মেমরিতে মুছি (পর্দায় নয়)
  switch (page) {                              // ২. মেমরিতে আঁকি
    case 0: drawPage(ICON_THERMO, W_TEMP, W_TEMP_W, tempC, "C", 1); break;
    case 1: drawPage(ICON_DROP, W_HUM, W_HUM_W, hum, "%", 0); break;
    case 2: drawPage(ICON_SUN, W_LIGHT, W_LIGHT_W, light, "%", 0);
            oled.drawRect(80, 30, 46, 14, SSD1306_WHITE);           // আলোর দণ্ড
            oled.fillRect(82, 32, (int)(light * 42 / 100), 10, SSD1306_WHITE); break;
    case 3: drawPage(ICON_LEAF, W_SOIL, W_SOIL_W, soil, "%", 0); break;
  }
  for (int i = 0; i < N_PAGES; i++) {          // নিচে পাতার বিন্দু
    if (i == page) oled.fillCircle(52 + i * 8, 59, 3, SSD1306_WHITE);
    else oled.drawCircle(52 + i * 8, 59, 3, SSD1306_WHITE);
  }
  oled.display();                              // ৩. একবারে পর্দায় পাঠাই
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(SOIL_PWR, OUTPUT);
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
  dht.begin();
}

void loop() {
  readSensors();
  if (justPressed()) {
    lastTouch = millis();
    if (dimmed) { oled.dim(false); dimmed = false; }   // ম্লান থাকলে শুধু জাগাই
    else page = (page + 1) % N_PAGES;
  }
  if (!dimmed && millis() - lastTouch > 30000) { oled.dim(true); dimmed = true; }
  if (due(tDraw, 200)) drawScreen();           // সেকেন্ডে ৫ বার, তার বেশি নয়
}
