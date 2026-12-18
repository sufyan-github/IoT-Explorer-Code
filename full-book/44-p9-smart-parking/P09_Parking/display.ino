// P9 – display.ino: খালি জায়গা বড় করে, মোট, আজকের ঢোকা-বের, আর বার্তা

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawScreen() {
  oled.clearDisplay();
  oled.drawBitmap(0, 1, ICON_P, 16, 16, 1);
  oled.drawBitmap(20, 0, W_FREE, W_FREE_W, 18, 1);         // "খালি জায়গা"
  oled.setTextSize(4);
  oled.setCursor(0, 18);
  oled.print(CAPACITY - parked);                           // বড় সংখ্যা
  oled.setTextSize(1);
  oled.setCursor(40, 24); oled.printf("/ %d", CAPACITY);
  oled.setCursor(76, 24); oled.printf("in  %d", entered);
  oled.setCursor(76, 34); oled.printf("out %d", left);
  if (message && millis() - messageAt < 3000)              // ৩ সেকেন্ড বার্তা
    oled.drawBitmap(0, 46, message, messageW, 18, 1);
  else {
    oled.drawBitmap(0, 46, ICON_CAR, 16, 16, 1);
    oled.setCursor(22, 52);
    oled.printf("%d parked", parked);
  }
  oled.display();
}
