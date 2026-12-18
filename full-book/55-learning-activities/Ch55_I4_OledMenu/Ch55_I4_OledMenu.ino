// অধ্যায় ৫৫ · অনুশীলন I4 – OLED-এ তিন পাতা: ছোট চাপে পরের পাতা, লম্বা চাপে উল্টো রং
// সংযোগ: OLED 21/22 · DHT11 → 4 · LDR AO → 34 · বোতাম 17 ↔ GND
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
DHT dht(4, DHT11);
const int BUTTON = 17, LDR = 34;
int page = 0;
bool inverted = false;

void handleButton() {
  static unsigned long tDown = 0;
  bool down = digitalRead(BUTTON) == LOW;
  if (down && !tDown) tDown = millis();
  if (!down && tDown) {
    unsigned long held = millis() - tDown;
    tDown = 0;
    if (held > 30 && held < 600) page = (page + 1) % 3;       // ছোট চাপ
    else if (held >= 600) { inverted = !inverted; oled.invertDisplay(inverted); }
  }
}

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  dht.begin();
  Wire.begin(21, 22);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
}

void loop() {
  handleButton();
  static unsigned long tDraw = 0;
  if (millis() - tDraw < 300) return;
  tDraw = millis();
  oled.clearDisplay(); oled.setTextSize(1); oled.setCursor(0, 0);
  oled.printf("PAGE %d/3", page + 1);
  oled.setTextSize(2); oled.setCursor(0, 24);
  if (page == 0) oled.printf("%.0f C", dht.readTemperature());
  else if (page == 1) oled.printf("L %d", analogRead(LDR));
  else oled.printf("%lus", millis() / 1000);
  oled.display();
}
