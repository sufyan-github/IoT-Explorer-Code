// P20 – display.ino: তিন পাতার OLED (বাতি · শক্তি · নেটওয়ার্ক), বোতাম, বাজার

void displayBegin() {
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void chirp(int n) {                           // n-টি ছোট বিপ: আদেশ পৌঁছেছে
  for (int i = 0; i < n; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delay(60);
    digitalWrite(BUZZER_PIN, LOW); delay(80);
  }
}

void drawScreen() {
  const uint8_t *room[] = {W_ROOM1, W_ROOM2, W_ROOM3};
  const int roomW[] = {W_ROOM1_W, W_ROOM2_W, W_ROOM3_W};
  oled.clearDisplay();
  oled.setTextSize(1);
  if (page == 0) {                            // তিন ঘরের বাতি
    for (int i = 0; i < 3; i++) {
      int y = i * 20;
      oled.drawBitmap(0, y, room[i], roomW[i], 16, 1);
      oled.setCursor(84, y + 5);
      if (!L[i].on) oled.print("OFF");
      else if (L[i].dimmable && L[i].duty < 255)
        oled.printf("%d%%", L[i].duty * 100 / 255);
      else oled.print("ON");
      if (L[i].on) oled.fillCircle(122, y + 8, 4, 1);   // ভরা বৃত্ত = জ্বলছে
      else oled.drawCircle(122, y + 8, 4, 1);
    }
    oled.setCursor(0, 57); oled.print(autoMode ? "auto" : "manual");
  } else if (page == 1) {                     // খরচ আর সাশ্রয়
    double used = totalWh(), saved = totalSaved();
    oled.drawBitmap(0, 0, W_USED, W_USED_W, 16, 1);
    oled.setTextSize(2); oled.setCursor(0, 17); oled.printf("%.1f Wh", used);
    oled.setTextSize(1);
    oled.drawBitmap(0, 36, W_SAVED, W_SAVED_W, 16, 1);
    oled.setCursor(0, 54); oled.printf("%.1f Wh", saved);
    if (used + saved > 0) {
      oled.setCursor(80, 54);
      oled.printf("%d%%", (int)(saved * 100 / (used + saved)));
    }
  } else {                                    // মোবাইল নেটওয়ার্ক
    if (!netOk) oled.drawBitmap(0, 0, W_NONET, W_NONET_W, 16, 1);
    else { oled.setCursor(0, 4); oled.print("GSM ok"); }
    for (int b = 0; b < 4; b++) {             // সংকেতের চার দাগ (CSQ ১০, ১৫, ২০, ২৫)
      int h = 4 + b * 4;
      if (csq != 99 && csq >= 10 + b * 5) oled.fillRect(100 + b * 7, 18 - h, 5, h, 1);
      else oled.drawRect(100 + b * 7, 18 - h, 5, h, 1);
    }
    oled.setCursor(0, 26); oled.printf("CSQ %d  SMS %d/%d", csq, smsToday, SMS_DAY_MAX);
    oled.setCursor(0, 40); oled.print("Last: "); oled.print(lastCmd.substring(0, 15));
  }
  oled.display();
}

// ছোট চাপ: বাতি ১ চালু/বন্ধ (দেয়ালের সুইচের মতো) · ১ s চেপে ধরা: পরের পাতা
void handleButton() {
  static unsigned long tDown = 0;
  bool down = digitalRead(BUTTON_PIN) == LOW;
  unsigned long now = millis();
  if (down && !tDown) tDown = now;
  if (!down && tDown) {
    unsigned long held = now - tDown;
    tDown = 0;
    if (held > 30 && held < 1000) setLight(0, !L[0].on, "বোতাম");
    else if (held >= 1000) page = (page + 1) % 3;
  }
}
