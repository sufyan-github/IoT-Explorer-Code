// P12 – display.ino: মোড (বাংলা), তাপমাত্রা, তিন যন্ত্রের অবস্থা, সতর্কতা

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawItem(int x, const uint8_t *icon, const char *state, Cmd c) {
  oled.drawBitmap(x + 4, 22, icon, 16, 16, 1);
  oled.setTextSize(1);
  oled.setCursor(x, 41); oled.print(state);
  oled.setCursor(x, 51); oled.print(c == C_AUTO ? "auto" : "hand");   // নিজে, না হাতে
}

void drawScreen() {
  oled.clearDisplay();
  if (millis() < alertUntil)    oled.drawBitmap(0, 0, W_ALERT, W_ALERT_W, 18, 1);
  else if (mode == M_HOME)      oled.drawBitmap(0, 0, MD_HOME, MD_HOME_W, 18, 1);
  else if (mode == M_NIGHT)     oled.drawBitmap(0, 0, MD_NIGHT, MD_NIGHT_W, 18, 1);
  else                          oled.drawBitmap(0, 0, MD_AWAY, MD_AWAY_W, 18, 1);
  oled.setTextSize(1); oled.setCursor(92, 6);
  if (isnan(tempC)) oled.print("--C"); else oled.printf("%.0fC", tempC);

  drawItem(0, ICON_BULB, light.on ? "ON" : "off", light.cmd);
  drawItem(44, ICON_FAN, fan.on ? "ON" : "off", fan.cmd);
  oled.drawBitmap(92, 22, ICON_DOOR, 16, 16, 1);
  oled.setCursor(88, 41); oled.print(doorOpen ? "open" : "shut");
  oled.display();
}
