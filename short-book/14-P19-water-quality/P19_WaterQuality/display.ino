// P19 – display.ino: পাঁচ পাতার OLED, RGB-র রং, বাজার, বোতাম

unsigned long muteUntil = 0;

void displayBegin() {
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void gradeWord(int x, int y, Grade g) {           // বাংলা শব্দের ছবি (oled_art.h)
  if (g == G_OK) oled.drawBitmap(x, y, ART_OK, ART_OK_W, ART_OK_H, 1);
  else if (g == G_WARN) oled.drawBitmap(x, y, ART_WARN, ART_WARN_W, ART_WARN_H, 1);
  else if (g == G_BAD) oled.drawBitmap(x, y, ART_BAD, ART_BAD_W, ART_BAD_H, 1);
  else oled.drawBitmap(x, y, ART_WAIT, ART_WAIT_W, ART_WAIT_H, 1);
}

void val(float v, int dec, const char *unit) {    // NAN হলে "--"
  if (isnan(v)) oled.print("--"); else oled.printf("%.*f%s", dec, v, unit);
}

const char *mark(Grade g) {                       // ঠিক, সাবধান, অনিরাপদ
  return g == G_OK ? " ok" : g == G_WARN ? " !" : g == G_BAD ? " X" : "";
}

void drawScreen() {
  oled.clearDisplay();
  oled.setTextSize(1);
  switch (page) {
    case 0:                                       // সারাংশ
      gradeWord(0, 0, overall);
      oled.setCursor(0, 22); oled.print("pH  ");
      val(phVal, 2, ""); oled.print(mark(gPh));
      oled.setCursor(0, 32); oled.print("TDS ");
      val(tdsPpm, 0, " ppm"); oled.print(mark(gTds));
      oled.setCursor(0, 42); oled.print("Turb ");
      val(turbPct, 1, "%"); oled.print(mark(gTurb));
      oled.setCursor(0, 52); oled.print("Water "); val(waterC, 1, " C");
      break;
    case 1: {                                     // pH, ০–১৪ দাগে
      oled.setCursor(0, 0); oled.print("pH"); gradeWord(50, 0, gPh);
      oled.setTextSize(3); oled.setCursor(0, 20); val(phVal, 2, "");
      oled.drawRect(0, 52, 128, 8, 1);
      oled.fillRect(6.5 * 128 / 14, 52, 2 * 128 / 14, 8, 1);   // ৬.৫–৮.৫ ভরাট
      if (!isnan(phVal)) {                          // দাগের ওপর তীর
        int x = phVal * 127 / 14;
        oled.fillTriangle(x - 3, 46, x + 3, 46, x, 51, 1);
      }
      break;
    }
    case 2:                                       // TDS আর পানির তাপ
      oled.setCursor(0, 0); oled.print("TDS"); gradeWord(50, 0, gTds);
      oled.setTextSize(3); oled.setCursor(0, 20); val(tdsPpm, 0, "");
      oled.setTextSize(1); oled.setCursor(96, 34); oled.print("ppm");
      oled.setCursor(0, 54); oled.print("Water "); val(waterC, 1, " C");
      break;
    case 3:                                       // ঘোলাভাব
      oled.drawBitmap(0, 0, ART_TURB, ART_TURB_W, ART_TURB_H, 1);
      oled.setTextSize(3); oled.setCursor(0, 22); val(turbPct, 1, "%");
      oled.drawRect(0, 54, 128, 8, 1);
      if (!isnan(turbPct))                          // ২০%-এ পুরো দাগ
        oled.fillRect(0, 54, min(turbPct, 20.0f) * 128 / 20, 8, 1);
      break;
    default:                                      // পানির পাশের বাতাস
      oled.drawBitmap(0, 0, ART_AIR, ART_AIR_W, ART_AIR_H, 1);
      oled.setTextSize(2);
      oled.setCursor(0, 24); val(airC, 1, " C");
      oled.setCursor(0, 46); val(airHum, 0, " %");
  }
  for (int i = 0; i < 5; i++)                       // পাতার দাগ: এখনকার পাতা লম্বা
    oled.fillRect(108 + i * 4, i == page ? 60 : 62, 2, i == page ? 4 : 2, 1);
  oled.display();
}

void outputs() {
  unsigned long now = millis();
  bool blink = (now / 400) % 2;
  digitalWrite(LED_G, overall == G_OK || overall == G_WARN);   // হলুদ = লাল + সবুজ
  digitalWrite(LED_R, overall == G_WARN || (overall == G_BAD && blink));
  digitalWrite(LED_B, overall == G_NONE && blink);   // নীল: এখনো মাপ নেই
  static Grade last = G_NONE;
  static unsigned long tAlarm = 0;
  // নতুন বিপদ, বা আগের বিপদের ১০ মিনিট পর: আবার বাজাও
  if (overall == G_BAD && (last != G_BAD || now - tAlarm > 600000)) tAlarm = now;
  last = overall;
  unsigned long dt = now - tAlarm;                  // তিনটি বিপ: ২০০ ms করে
  bool beep = overall == G_BAD && now > muteUntil && dt < 1500 && dt % 500 < 200;
  digitalWrite(BUZZER_PIN, beep);                                     // তিনটি বিপ
}

// ছোট চাপ: পরের পাতা · ২ s চেপে ধরা: বাজার ৩০ মিনিট চুপ
void handleButton() {
  static unsigned long tDown = 0;
  static bool longDone = false;
  bool down = digitalRead(BUTTON_PIN) == LOW;
  unsigned long now = millis();
  if (down && !tDown) { tDown = now; longDone = false; }
  if (down && tDown && !longDone && now - tDown > 2000) {
    longDone = true; muteUntil = now + 1800000;
    digitalWrite(BUZZER_PIN, HIGH); delay(60); digitalWrite(BUZZER_PIN, LOW);
  }
  if (!down && tDown) {
    if (!longDone && now - tDown > 30) page = (page + 1) % 5;
    tDown = 0;
  }
}
