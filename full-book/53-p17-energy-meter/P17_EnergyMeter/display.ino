// P17 – display.ino: বাংলায় অবস্থা, ক্ষমতা, শক্তি আর টাকা; আলো, বাজার; বোতাম

void displayBegin() {
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawScreen() {
  const uint8_t *art[] = {ST_NONE, ST_STBY, ST_ON, ST_CUT, ST_TRIP};
  const int w[] = {ST_NONE_W, ST_STBY_W, ST_ON_W, ST_CUT_W, ST_TRIP_W};
  oled.clearDisplay();
  oled.drawBitmap(0, 0, art[state], w[state], 18, 1);
  if (leftOn) oled.drawBitmap(56, 0, W_LEFT, W_LEFT_W, 18, 1);
  oled.setTextSize(2); oled.setCursor(0, 22);
  if (!inaOk) oled.print("INA219?");
  else if (mW < 1000) oled.printf("%.0f mW", mW);
  else oled.printf("%.2f W", mW / 1000);
  oled.setTextSize(1);
  oled.setCursor(0, 41); oled.printf("%.0f mA  %.2f V", mA, busV);
  oled.setCursor(0, 54);
  float m = monthTk();
  if (isnan(m)) oled.printf("%.2f Wh", energyWh);
  else oled.printf("%.2f Wh  Tk%.0f/mo", energyWh, m);
  oled.display();
}

void outputs() {
  unsigned long now = millis();
  bool blink = (now / 300) % 2;
  digitalWrite(LED_G, state == P_ON && !leftOn);
  digitalWrite(LED_Y, state == P_STBY || (leftOn && blink));
  digitalWrite(LED_R, state == P_TRIP && blink);
  bool tripBeep = state == P_TRIP && now - tripAt < 5000 && blink;   // প্রথম ৫ s
  bool leftBeep = leftOn && (now % 60000) < 150;                      // মিনিটে এক বিপ
  digitalWrite(BUZZER_PIN, tripBeep || leftBeep);
}

// ছোট চাপ: লোড চালু/বন্ধ · ২ s: কাটা থাকলে ফেরানো, নইলে হিসাব শূন্য
void handleButton() {
  static unsigned long tDown = 0;
  bool down = digitalRead(BUTTON_PIN) == LOW;
  if (down && !tDown) tDown = millis();
  if (!down && tDown) {
    unsigned long held = millis() - tDown;
    tDown = 0;
    if (held > 30 && held < 1000 && state != P_TRIP) setRelay(!relayOn);
  }
  if (down && tDown && millis() - tDown > 2000) {
    if (state == P_TRIP) resetTrip(); else resetCount();
    digitalWrite(BUZZER_PIN, HIGH); delay(80); digitalWrite(BUZZER_PIN, LOW);
    tDown = 0;
    while (digitalRead(BUTTON_PIN) == LOW) delay(10);
  }
}
