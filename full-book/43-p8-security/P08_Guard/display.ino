// P8 – display.ino: অবস্থা (বড় বাংলা), উল্টো গোনা, অঞ্চল, কোডের চিহ্ন, শেষ ঘটনা

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawScreen() {
  const uint8_t *sw[] = {ST_OFF, ST_EXIT, ST_ARMED, ST_ENTRY, ST_ALARM};
  const int sww[] = {ST_OFF_W, ST_EXIT_W, ST_ARMED_W, ST_ENTRY_W, ST_ALARM_W};
  unsigned long now = millis(), inState = now - tState;
  oled.clearDisplay();
  oled.drawBitmap(0, 0, sw[state], sww[state], 22, SSD1306_WHITE);   // ওপরে: অবস্থা

  oled.setTextSize(1);
  oled.setCursor(0, 28);
  if (state == EXIT_WAIT || state == ENTRY_WAIT) {                  // উল্টো গোনা
    unsigned long total = state == EXIT_WAIT ? EXIT_MS : ENTRY_MS;
    oled.setTextSize(2);
    oled.printf("%lu", (total - min(inState, total)) / 1000 + 1);
  } else if (state == ALARM) {
    oled.printf("%s %s", cause, sirenOn ? "" : "(quiet)");
  } else if (state == OFF && now < WARMUP_MS) {
    oled.printf("PIR wait %lus", (WARMUP_MS - now) / 1000);
  } else if (logCount > 0) {                                       // শেষ ঘটনা
    const char *n[] = {"ARM", "DISARM", "DOOR", "SUSPECT", "ALARM", "WRONG", "LOCK"};
    LogItem e = logBook[(logCount - 1) % 8];
    oled.printf("%02lu:%02lu %s", e.sec / 60 % 60, e.sec % 60, n[e.ev]);
  }
  oled.setTextSize(1);
  oled.setCursor(70, 30);  // দেওয়া কোড: . আর -
  for (char c : entry) oled.print(c == 'S' ? ". " : "- ");

  bool showWrong = wrongMsg && now - messageAt < 2000;
  if (now < lockUntil) oled.drawBitmap(0, 46, W_LOCKED, W_LOCKED_W, 18, 1);
  else if (showWrong)  oled.drawBitmap(0, 46, W_WRONG, W_WRONG_W, 18, 1);
  else {  // নিচে: দুই অঞ্চল
    oled.drawBitmap(0, 46, W_DOOR, W_DOOR_W, 18, SSD1306_WHITE);
    if (doorNow) oled.fillRect(50, 50, 10, 10, 1); else oled.drawRect(50, 50, 10, 10, 1);
    oled.drawBitmap(70, 46, W_ROOM, W_ROOM_W, 18, SSD1306_WHITE);
    if (roomNow) oled.fillRect(98, 50, 10, 10, 1); else oled.drawRect(98, 50, 10, 10, 1);
  }
  oled.display();
}
