// P3 – display.ino: অবস্থা, মাটি, লক্ষ্য, অপেক্ষার সময় আর আজকের পানি

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawScreen() {
  const uint8_t *stw[] = {ST_IDLE, ST_DOSING, ST_SOAK, ST_PAUSE, ST_FAULT};
  const int ww[] = {ST_IDLE_W, ST_DOSING_W, ST_SOAK_W, ST_PAUSE_W, ST_FAULT_W};
  const uint8_t *icon[] = {ICON_LEAF, ICON_DROP, ICON_CLOCK, ICON_PAUSE, ICON_WARN};
  oled.clearDisplay();
  oled.drawBitmap(0, 1, icon[state], 16, 16, SSD1306_WHITE);   // ওপরে: অবস্থা
  oled.drawBitmap(20, 0, stw[state], ww[state], 18, SSD1306_WHITE);
  oled.setTextSize(1);
  if (state == DOSING || state == SOAKING) {   // ডানে ওপরে: কত নম্বর দফা
    oled.setCursor(104, 0);
    oled.printf("%d/%d", doses + (state == DOSING), MAX_DOSES);
  }
  oled.setTextSize(3);                                         // মাঝে: মাটি %
  oled.setCursor(0, 20);
  if (soilPct < 0) oled.print("--"); else oled.printf("%d%%", soilPct);
  oled.setTextSize(1);
  oled.setCursor(84, 22);
  oled.printf("%d-%d%%", START_BELOW, STOP_AT);                // লক্ষ্যের সীমা
  if (state == SOAKING) {                                      // অপেক্ষার বাকি সময়
    unsigned long left = (SOAK_MS - (millis() - tState)) / 1000;
    oled.setCursor(84, 34);
    oled.printf("%lu:%02lu", left / 60, left % 60);
  }
  if (state == FAULT) {                                        // নিচে: সমস্যার কারণ
    const uint8_t *fw[] = {ST_FAULT, FT_NORISE, FT_SENSOR, FT_LIMIT, FT_PUMP};
    const int fww[] = {ST_FAULT_W, FT_NORISE_W, FT_SENSOR_W, FT_LIMIT_W, FT_PUMP_W};
    oled.drawBitmap(0, 46, fw[fault], fww[fault], 18, SSD1306_WHITE);
  } else {                                                     // নিচে: আজ কত পানি
    oled.drawBitmap(0, 46, W_TODAY, W_TODAY_W, 18, SSD1306_WHITE);
    oled.setCursor(W_TODAY_W + 6, 52);
    oled.printf("%.0f ml", mlToday);
  }
  oled.display();
}
