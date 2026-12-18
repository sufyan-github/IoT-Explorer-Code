// P1 – display.ino: চার পাতার OLED (আইকন, বাংলা শিরোনাম, বড় সংখ্যা), ওপরে অবস্থা-সারি

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void statusBar() {                                         // ডানে: সময় আর Wi-Fi চিহ্ন
  struct tm now;
  oled.setTextSize(1);
  oled.setCursor(92, 0);
  if (getLocalTime(&now, 0)) oled.printf("%02d:%02d", now.tm_hour, now.tm_min);
  if (WiFi.status() == WL_CONNECTED)
    for (int i = 0; i < 3; i++) oled.fillRect(122 + 2 * i, 6 - 2 * i, 1, 2 + 2 * i, 1);
}

void bigNumber(float v, int decimals, const char *unit) {
  oled.setTextSize(3);
  oled.setCursor(0, 20);                                  // ২০–৪৪: বাংলা সারির ওপরে
  if (isnan(v)) oled.print("--"); else oled.print(v, decimals);
  oled.setTextSize(2);
  oled.print(unit);
}

void smallLine(const uint8_t *word, int w, const char *text) {   // নিচের সারি
  oled.drawBitmap(0, 46, word, w, 18, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(w + 6, 52);
  oled.print(text);
}

void drawScreen() {
  char buf[16];
  oled.clearDisplay();
  switch (page) {
    case 0:                                                // তাপমাত্রা + অনুভূত
      oled.drawBitmap(0, 1, ICON_THERMO, 16, 16, SSD1306_WHITE);
      oled.drawBitmap(20, 0, W_TEMP, W_TEMP_W, 18, SSD1306_WHITE);
      bigNumber(tempC, 1, "C");
      snprintf(buf, sizeof(buf), "%.1fC %s", feelsC, heatLevel(feelsC));
      smallLine(W_FEELS, W_FEELS_W, buf);
      break;
    case 1:                                                // আর্দ্রতা + শিশিরাঙ্ক
      oled.drawBitmap(0, 1, ICON_DROP, 16, 16, SSD1306_WHITE);
      oled.drawBitmap(20, 0, W_HUM, W_HUM_W, 18, SSD1306_WHITE);
      bigNumber(hum, 0, "%");
      snprintf(buf, sizeof(buf), "%.1fC", dewC);
      smallLine(W_DEW, W_DEW_W, buf);
      break;
    case 2: {                                              // আলো + দিন/রাত
      bool day = lightPct >= 20;
      oled.drawBitmap(0, 1, day ? ICON_SUN : ICON_MOON, 16, 16, SSD1306_WHITE);
      oled.drawBitmap(20, 0, W_LIGHT, W_LIGHT_W, 18, SSD1306_WHITE);
      bigNumber(lightPct, 0, "%");
      if (day) oled.drawBitmap(0, 46, W_DAY, W_DAY_W, 18, SSD1306_WHITE);
      else     oled.drawBitmap(0, 46, W_NIGHT, W_NIGHT_W, 18, SSD1306_WHITE);
      break;
    }
    case 3:                                                // বৃষ্টি
      oled.drawBitmap(0, 1, ICON_RAIN, 16, 16, SSD1306_WHITE);
      oled.drawBitmap(20, 0, W_RAIN, W_RAIN_W, 18, SSD1306_WHITE);
      bigNumber(rainPct, 0, "%");
      if (rainPct < 10)      oled.drawBitmap(0, 46, W_DRY, W_DRY_W, 18, 1);
      else if (rainPct < 50) oled.drawBitmap(0, 46, W_DRIZZLE, W_DRIZZLE_W, 18, 1);
      else                   oled.drawBitmap(0, 46, W_HEAVY, W_HEAVY_W, 18, 1);
      break;
  }
  statusBar();
  oled.display();                                          // একবারেই পর্দায় (অধ্যায় ৩৩)
}
