// P14 – display.ino: OLED (অবস্থা, মান, জানালা-দণ্ড), তিন LED, বাজার

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawScreen() {
  oled.clearDisplay();
  if (mode == MD_STORM)            oled.drawBitmap(0, 0, ST_STORM, ST_STORM_W, 18, 1);
  else if (mode == MD_HAND_OPEN)   oled.drawBitmap(0, 0, ST_HAND, ST_HAND_W, 18, 1);
  else if (why == W_FAULT)         oled.drawBitmap(0, 0, ST_FAULT, ST_FAULT_W, 18, 1);
  else if (tempC >= T_ALARM)       oled.drawBitmap(0, 0, ST_HOT, ST_HOT_W, 18, 1);
  else if (tempC >= T_FULL)        oled.drawBitmap(0, 0, ST_WARM, ST_WARM_W, 18, 1);
  else                             oled.drawBitmap(0, 0, ST_OK, ST_OK_W, 18, 1);
  oled.setTextSize(1);
  oled.setCursor(92, 2); oled.print(fanOn ? "FAN" : "");

  oled.setTextSize(2); oled.setCursor(0, 22);
  if (isnan(tempC)) oled.print("--");
  else oled.printf("%.0fC %.0f%%", tempC, hum);

  oled.setTextSize(1); oled.setCursor(0, 38);        // জানালা: দণ্ড আর %
  oled.printf("vent %3d%%", ventPct);
  oled.drawRect(60, 38, 66, 8, 1);
  oled.fillRect(61, 39, ventPct * 64 / 100, 6, 1);
  if (soil < SOIL_DRY) oled.drawBitmap(0, 46, W_WATER, W_WATER_W, 18, 1);
  else { oled.setCursor(0, 54); oled.printf("min %.0f max %.0f", tMin, tMax); }
  oled.display();
}

void signals() {                       // সবুজ ঠিক · হলুদ গরম বা হাতে · লাল খুব গরম
  unsigned long now = millis();
  bool hot = tempC >= T_ALARM, fault = why == W_FAULT;
  bool warm = tempC >= T_FULL || mode != MD_AUTO;
  digitalWrite(LED_R, hot);
  digitalWrite(LED_Y, fault ? (now / 500) % 2 : (!hot && warm));
  digitalWrite(LED_G, !hot && !warm && !fault);
  digitalWrite(BUZZER_PIN, hot && (now % 3000) < 150);   // খুব গরমে মাঝে বিপ
}
