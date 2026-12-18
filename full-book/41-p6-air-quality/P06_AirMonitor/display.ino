// P6 – display.ino: গরম হওয়ার পর্দা, আর তিন পাতা: মান · শেষ ১ ঘণ্টা · তাপ ও ভিত্তি

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawWarmup(unsigned long left) {      // বাকি সময় মিনিট:সেকেন্ডে
  oled.clearDisplay();
  oled.drawBitmap(0, 1, ICON_WIND, 16, 16, SSD1306_WHITE);
  oled.drawBitmap(20, 0, W_WARM, W_WARM_W, 18, SSD1306_WHITE);
  oled.setTextSize(3);
  oled.setCursor(10, 30);
  oled.printf("%lu:%02lu", left / 60, left % 60);
  oled.display();
}

void drawLevelPage() {
  const uint8_t *lv[] = {LV_GOOD, LV_FAIR, LV_POOR, LV_VPOOR};
  const int lw[] = {LV_GOOD_W, LV_FAIR_W, LV_POOR_W, LV_VPOOR_W};
  const uint8_t *ad[] = {AD_FINE, AD_WATCH, AD_OPEN, AD_FIND};
  const int aw[] = {AD_FINE_W, AD_WATCH_W, AD_OPEN_W, AD_FIND_W};
  oled.drawBitmap(0, 1, ICON_WIND, 16, 16, SSD1306_WHITE);
  oled.drawBitmap(20, 0, W_AIR, W_AIR_W, 18, SSD1306_WHITE);
  oled.drawBitmap(0, 21, lv[level], lw[level], 22, SSD1306_WHITE);   // বড় করে স্তর
  oled.setTextSize(1);
  oled.setCursor(100, 30);
  oled.printf("%.2f", ratio);                                       // Rs/R0
  oled.drawBitmap(0, 46, ad[level], aw[level], 18, SSD1306_WHITE);  // পরামর্শ
}

void drawGraphPage() {                     // শেষ ৬০ মিনিট, প্রতি বিন্দু ২ পিক্সেল
  oled.drawBitmap(0, 1, ICON_CHART, 16, 16, SSD1306_WHITE);
  oled.drawBitmap(20, 0, W_HOUR, W_HOUR_W, 18, SSD1306_WHITE);
  auto yOf = [](float r) { return 63 - (int)(constrain(r, 0, 1.2) / 1.2 * 42); };
  const float edge[3] = {GOOD, FAIR, POOR};
  for (int k = 0; k < 3; k++)              // স্তরের সীমা: বিন্দু-রেখা
    for (int x = 4; x < 124; x += 4) oled.drawPixel(x, yOf(edge[k]), SSD1306_WHITE);
  int start = 60 - histCount;
  for (int i = start + 1; i < 60; i++)
    oled.drawLine(4 + (i - 1) * 2, yOf(history[i - 1] / 100.0),
                  4 + i * 2, yOf(history[i] / 100.0), SSD1306_WHITE);
}

void drawClimatePage() {
  oled.drawBitmap(0, 1, ICON_THERMO, 16, 16, SSD1306_WHITE);
  oled.drawBitmap(20, 0, W_TEMP, W_TEMP_W, 18, SSD1306_WHITE);
  oled.setTextSize(2);
  oled.setCursor(0, 22);
  oled.printf("%.0fC %.0f%%", tempC, hum);
  oled.drawBitmap(0, 46, W_BASE, W_BASE_W, 18, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(W_BASE_W + 6, 46);
  oled.printf("%.0fC %.0f%%", baseT, baseH);        // ভিত্তির সময়ের অবস্থা
  oled.setCursor(W_BASE_W + 6, 56);
  bool differs = fabs(tempC - baseT) > 8 || fabs(hum - baseH) > 25;
  oled.printf("%.1fh%s", (millis() - baseSince) / 3600000.0, differs ? " !" : "");
}

void drawScreen() {
  oled.clearDisplay();
  if (millis() - savedAt < 1500 && savedAt > 0) {   // নতুন ভিত্তি: "সংরক্ষিত"
    oled.drawBitmap(20, 20, W_SAVED, W_SAVED_W, 18, SSD1306_WHITE);
  } else if (page == 0) drawLevelPage();
  else if (page == 1) drawGraphPage();
  else drawClimatePage();
  oled.setTextSize(1);
  oled.setCursor(110, 0);
  oled.printf("%d/3", page + 1);
  oled.display();
}
