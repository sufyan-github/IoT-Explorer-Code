// P18 – display.ino: বাংলায় সিদ্ধান্ত, মাপ; আলো; বোতাম

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED নেই");
  oled.setTextColor(SSD1306_WHITE);
}

void drawScreen() {
  const uint8_t *art[] = {ST_WAIT, ST_WATER, ST_RAIN, ST_WET, ST_FCAST,
                          ST_DONE, ST_FAULT};
  const int w[] = {ST_WAIT_W, ST_WATER_W, ST_RAIN_W, ST_WET_W, ST_FCAST_W,
                   ST_DONE_W, ST_FAULT_W};
  oled.clearDisplay();
  oled.drawBitmap(0, 0, art[decision], w[decision], 18, 1);   // সিদ্ধান্ত
  oled.setTextSize(1);
  oled.setCursor(0, 20);
  oled.printf("soil %d%%  rain %s", soilPct, rainNow ? "YES" : "no");
  oled.setCursor(0, 29);
  if (isnan(tempC)) oled.print("temp --");
  else oled.printf("%.0fC  min %.0f max %.0f", tempC,
                   min(tMin, tempC), max(tMax, tempC));
  oled.setCursor(0, 38);
  oled.printf("need %.0f ml  gave %.0f", needMl, givenMl);
  if (hourNow() < 0) {                      // সময় জানা নেই
    oled.setCursor(0, 54); oled.print("set clock: t...");
  } else if (WiFi.status() != WL_CONNECTED) {   // নিচে বাংলায় "অফলাইন"
    oled.drawBitmap(0, 46, W_OFF, W_OFF_W, W_OFF_H, 1);
    oled.setCursor(84, 54); oled.printf("%.1fL", savedMl / 1000);
  } else if (!isnan(fcMm)) {
    oled.setCursor(0, 54);
    oled.printf("fc %.1fmm %.0f%% %.1fL", fcMm, fcProb, savedMl / 1000);
  } else {
    oled.setCursor(0, 54); oled.printf("saved %.1f L", savedMl / 1000);
  }
  oled.display();
}

void outputs() {
  bool blink = (millis() / 300) % 2;
  bool skip = decision == D_SKIP_RAIN || decision == D_SKIP_WET
           || decision == D_SKIP_FCAST;
  bool ok = decision == D_WAIT || decision == D_DONE;
  digitalWrite(LED_G, ok || (decision == D_WATER && blink));
  digitalWrite(LED_Y, skip);
  digitalWrite(LED_R, decision == D_FAULT && blink);
}

void handleButton() {                       // ছোট চাপ: এখনই পানি · ২ s: আজ বাদ
  static unsigned long tDown = 0;
  bool down = digitalRead(BUTTON_PIN) == LOW;
  if (down && !tDown) tDown = millis();
  if (!down && tDown) {
    unsigned long held = millis() - tDown;
    tDown = 0;
    if (held > 30 && held < 1000 && decision != D_WATER) {
      if (needMl <= 0) needMl = potMl(KC * 4);   // সকালের হিসাব এখনো হয়নি
      startWatering(needMl);
    }
  }
  if (down && tDown && millis() - tDown > 2000) {
    decision = D_SKIP_WET;                  // মানুষ বলছে: আজ লাগবে না
    digitalWrite(RELAY_PIN, LOW);
    tDown = 0;
    while (digitalRead(BUTTON_PIN) == LOW) delay(10);
  }
}
