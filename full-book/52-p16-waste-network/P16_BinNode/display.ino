// P16 – display.ino: বাংলায় অবস্থা, ভরার দণ্ড, পূর্বাভাস; আলো, বাজার; বোতাম

static bool showNet = false;                // ছোট চাপে ঠিকানার পাতা

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawScreen() {
  oled.clearDisplay();
  if (showNet) {                            // সংগ্রাহকে বসানোর জন্য নাম আর ঠিকানা
    oled.setTextSize(1); oled.setCursor(0, 0);
    oled.printf("bin%d.local\n\n", binId);
    if (WiFi.getMode() == WIFI_AP)
      oled.printf("AP P16-Bin%d\n%s", binId, WiFi.softAPIP().toString().c_str());
    else oled.printf("IP %s", WiFi.localIP().toString().c_str());
    oled.display();
    return;
  }
  const uint8_t *art[] = {ST_OK, ST_SOON, ST_NOW, ST_FIRE, ST_FAULT};
  const int w[] = {ST_OK_W, ST_SOON_W, ST_NOW_W, ST_FIRE_W, ST_FAULT_W};
  oled.drawBitmap(0, 0, art[state], w[state], 18, 1);
  oled.setTextSize(1); oled.setCursor(110, 0); oled.printf("#%d", binId);
  if (ratio < SMELL) oled.drawBitmap(96, 44, W_SMELL, W_SMELL_W, 18, 1);
  oled.setTextSize(2); oled.setCursor(0, 22);
  if (isnan(fillPct)) oled.print("--%"); else oled.printf("%.0f%%", fillPct);
  int bar = isnan(fillPct) ? 0 : fillPct * 70 / 100;   // ভরার দণ্ড
  oled.drawRect(56, 24, 72, 12, 1); oled.fillRect(57, 25, bar, 10, 1);
  oled.setTextSize(1); oled.setCursor(0, 42);
  if (hoursToFull >= 0) oled.printf("full in %.1f h", hoursToFull);
  else oled.print("full in --");
  oled.setCursor(0, 54);
  oled.printf("score %d u%d", score, uses);
  oled.display();
}

void outputs() {
  bool blink = (millis() / 300) % 2;
  digitalWrite(LED_G, state == B_OK);
  digitalWrite(LED_Y, state == B_SOON || (state == B_FAULT && blink));
  digitalWrite(LED_R, state == B_NOW || (state == B_FIRE && blink));
  digitalWrite(BUZZER_PIN, state == B_FIRE && blink);   // শুধু আগুনে বাজনা
}

void handleButton() {                       // ছোট চাপ: ঠিকানা · ২ s: খালি করেছি
  static unsigned long tDown = 0;
  bool down = digitalRead(BUTTON_PIN) == LOW;
  if (down && !tDown) tDown = millis();
  if (!down && tDown) {
    unsigned long held = millis() - tDown;
    tDown = 0;
    if (held > 30 && held < 1000) showNet = !showNet;
  }
  if (down && tDown && millis() - tDown > 2000) {
    markEmptied("বোতাম");
    tDown = 0;
    while (digitalRead(BUTTON_PIN) == LOW) delay(10);   // ছাড়ার অপেক্ষা
  }
}
