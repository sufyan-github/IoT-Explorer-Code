// অধ্যায় ২২ – OLED ড্যাশবোর্ড: তাপমাত্রা, আর্দ্রতা, আলো আর আলোর চলমান রেখাচিত্র
// সংযোগ: OLED (3V3, GND, SDA 21, SCL 22); DHT11 DATA → GPIO 4 (VCC → 3V3);
//        LDR মডিউল AO → GPIO 34 (VCC → 3V3)
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHT dht(4, DHT11);
const int LDR_PIN = 34;
int darkRaw = 3800, brightRaw = 300;            // অধ্যায় ১৫-এর ক্যালিব্রেশন

const int GW = 128, GH = 28, GY = 34;           // রেখাচিত্রের প্রস্থ, উচ্চতা, শুরু
byte history[GW];                               // শেষ ১২৮টি আলো-মান (০–১০০)
float t = NAN, h = NAN;
unsigned long lastDht = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  dht.begin();
  for (int i = 0; i < GW; i++) history[i] = 0;
}

void loop() {
  if (millis() - lastDht > 2000) {              // DHT11: ২ সেকেন্ডে একবার
    t = dht.readTemperature();
    h = dht.readHumidity();
    lastDht = millis();
  }
  int light = constrain(map(analogRead(LDR_PIN), darkRaw, brightRaw, 0, 100), 0, 100);

  for (int i = 0; i < GW - 1; i++) history[i] = history[i + 1];   // বাঁয়ে সরাও
  history[GW - 1] = light;                                         // নতুন মান ডানে

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  if (isnan(t)) display.print("Temp: --");
  else          display.printf("Temp: %.0f C", t);
  display.setCursor(70, 0);
  if (isnan(h)) display.print("Hum: --");
  else          display.printf("Hum: %.0f%%", h);
  display.setCursor(0, 14);
  display.printf("Light: %d%%", light);
  display.fillRect(70, 14, light * 58 / 100, 7, SSD1306_WHITE);    // আলোর দণ্ড

  display.drawRect(0, GY - 1, GW, GH + 2, SSD1306_WHITE);
  for (int x = 1; x < GW; x++) {                                   // রেখাচিত্র আঁকা
    int y1 = GY + GH - history[x - 1] * GH / 100;
    int y2 = GY + GH - history[x] * GH / 100;
    display.drawLine(x - 1, y1, x, y2, SSD1306_WHITE);
  }
  display.display();
  delay(200);
}
