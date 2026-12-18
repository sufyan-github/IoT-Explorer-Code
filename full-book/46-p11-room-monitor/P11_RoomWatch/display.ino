// P11 – display.ino: অবস্থা (বাংলা), বড় করে মান, ২৪ ঘণ্টার আর্দ্রতা-রেখা

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawScreen() {
  oled.clearDisplay();
  if (level == LV_OK)        oled.drawBitmap(0, 0, ST_OK, ST_OK_W, 18, 1);
  else if (level == LV_WARN) oled.drawBitmap(0, 0, ST_WARN, ST_WARN_W, 18, 1);
  else                       oled.drawBitmap(0, 0, ST_ALARM, ST_ALARM_W, 18, 1);
  if (mutedUntil && millis() < mutedUntil)
    oled.drawBitmap(80, 0, W_MUTE, W_MUTE_W, 18, 1);
  if (WiFi.status() == WL_CONNECTED || WiFi.getMode() == WIFI_AP)
    oled.drawBitmap(112, 1, ICON_WIFI, 16, 16, 1);

  oled.setTextSize(2); oled.setCursor(0, 22);
  if (isnan(tempC)) oled.print("--");
  else oled.printf("%.0fC %.0f%%", tempC, hum);

  // নিচে ২৪ ঘণ্টার আর্দ্রতা: y 42–63, ৪০%–১০০% · দাগ = সতর্ক-সীমা
  const int Y0 = 63, HGT = 21;
  auto yOf = [&](float h) {
    return Y0 - (int)((constrain(h, 40, 100) - 40) * HGT / 60);
  };
  for (int x = 0; x < 128; x += 4) oled.drawPixel(x, yOf(warnH), 1);
  int lastX = -1, lastY = 0;
  for (int i = 0; i < histCount; i++) {
    int x = (HIST_N - histCount + i) * 127 / (HIST_N - 1);   // নতুনটি সবসময় ডানে
    int y = yOf(histH[histIndex(i)] / 10.0);
    if (lastX >= 0) oled.drawLine(lastX, lastY, x, y, 1);
    lastX = x; lastY = y;
  }
  oled.display();
}
