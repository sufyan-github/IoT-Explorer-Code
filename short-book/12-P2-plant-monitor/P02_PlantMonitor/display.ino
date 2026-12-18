// P2 – display.ino: চার পাতার OLED: মাটি · বাতাস · আলো · গাছ ও পরামর্শ

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void header(const uint8_t *icon, const uint8_t *word, int w) {  // ওপরের সারি
  oled.drawBitmap(0, 1, icon, 16, 16, SSD1306_WHITE);
  oled.drawBitmap(20, 0, word, w, 18, SSD1306_WHITE);
}

void bigNumber(float v, int decimals, const char *unit) {  // মাঝখানে বড় সংখ্যা (P1-এর মতো)
  oled.setTextSize(3);
  oled.setCursor(0, 20);
  if (isnan(v) || v < 0) oled.print("--"); else oled.print(v, decimals);
  oled.setTextSize(2);
  oled.print(unit);
}

void bottomLine(const uint8_t *word, int w, const char *text) {  // নিচের সারি
  oled.drawBitmap(0, 46, word, w, 18, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(w + 6, 52);
  oled.print(text);
}

void drawAdvice(int y) {  // সমস্যা অনুযায়ী বড় বাংলা পরামর্শ
  const uint8_t *a[] = {A_FINE, A_DRY, A_WET, A_HOT, A_COLD, A_DIM, A_SUNNY};
  const int aw[] = {A_FINE_W, A_DRY_W, A_WET_W, A_HOT_W, A_COLD_W, A_DIM_W, A_SUNNY_W};
  int w = aw[problem];
  oled.drawBitmap((128 - w) / 2, y, a[problem], w, 22, SSD1306_WHITE);
}

void drawScreen() {
  char buf[22];
  const Plant &p = PLANTS[plantIdx];
  oled.clearDisplay();
  switch (page) {
    case 0:                                                      // মাটি
      header(ICON_DROP, W_SOIL, W_SOIL_W);
      bigNumber(soilPct, 0, "%");
      snprintf(buf, sizeof(buf), "<%d%%  >%d%%", p.waterAt, p.tooWet);
      bottomLine(W_DRYV, W_DRYV_W, buf);  // কোন সীমায় শুকনো/বেশি ভেজা
      break;
    case 1:                                                      // বাতাস
      header(ICON_THERMO, W_AIR, W_AIR_W);
      bigNumber(tempC, 1, "C");
      snprintf(buf, sizeof(buf), "%.0f%% %.1fkPa", hum, vpdKpa);
      bottomLine(W_HUM, W_HUM_W, buf);
      break;
    case 2:  // আলো ও রোদের ঘণ্টা
      header(ICON_SUN, W_LIGHT, W_LIGHT_W);
      bigNumber(lightPct, 0, "%");
      snprintf(buf, sizeof(buf), "%.1fh (%.1fh)", sunToday, max(sunYesterday, 0.0f));
      bottomLine(W_SUN, W_SUN_W, buf);                           // আজ (গতকাল)
      break;
    case 3:                                                      // গাছ আর পরামর্শ
      if (millis() - savedAt < 1500 && savedAt > 0)
        oled.drawBitmap(20, 0, W_SAVED, W_SAVED_W, 18, SSD1306_WHITE);
      else
        header(ICON_LEAF, p.name, p.nameW);
      drawAdvice(22);
      oled.setTextSize(1);
      oled.setCursor(0, 54);
      oled.printf("soil %d%%  %.0fC  %.1fh", soilPct, tempC, sunToday);
      break;
  }
  oled.setTextSize(1);  // ডানে ওপরে: পাতা নম্বর
  oled.setCursor(110, 0);
  oled.printf("%d/4", page + 1);
  oled.display();
}
