// P15 – alert.ino: অবস্থা (ফেরার ফাঁকসহ), আলো-বাজার, বোতাম, পর্দা

void updateState() {
  State old = state;
  if (millis() - lastGood > 120000) state = S_FAULT;   // ২ মিনিট ভালো মাপ নেই
  else {
    float dropD = (state == S_DANGER) ? HYST_CM : 0;      // নামতে সীমার ২ সেমি নিচে
    float dropW = (state >= S_WATCH && state != S_FAULT) ? HYST_CM : 0;
    if (levelCm >= DANGER_CM - dropD) state = S_DANGER;
    else if (levelCm >= WARN_CM - dropW || rateCmH >= FAST_CM_H) state = S_WATCH;
    else state = S_SAFE;
  }
  if (state != old) {
    needSend = true;                         // অবস্থা বদলালে সঙ্গে সঙ্গে পাঠাও
    if (state == S_DANGER) mutedUntil = 0;   // নতুন বিপদে চুপ থাকা বাতিল
    Serial.printf("অবস্থা %d → %d · উচ্চতা %.1f সেমি · হার %.1f সেমি/ঘণ্টা\n",
                  old, state, levelCm, rateCmH);
  }
}

void handleButton() {             // ছোট চাপ: চুপ · ৩ s চেপে ধরা: বাজার পরীক্ষা
  static unsigned long tDown = 0;
  bool down = digitalRead(BUTTON_PIN) == LOW;
  if (down && !tDown) tDown = millis();
  if (!down && tDown) {
    unsigned long held = millis() - tDown;
    tDown = 0;
    if (held > 30 && held < 1000) mutedUntil = millis() + MUTE_MS;
  }
  if (down && tDown && millis() - tDown > 3000) {
    digitalWrite(BUZZER_PIN, HIGH); delay(500); digitalWrite(BUZZER_PIN, LOW);
    tDown = 0;
    Serial.println("বাজার পরীক্ষা: শুনতে পেলে ঠিক আছে");
  }
}

void outputs() {
  unsigned long now = millis();
  bool blink = (now / 300) % 2, muted = now < mutedUntil;
  digitalWrite(LED_G, state == S_SAFE);
  digitalWrite(LED_Y, state == S_WATCH || (state == S_FAULT && blink));
  digitalWrite(LED_R, state == S_DANGER && blink);
  bool siren = state == S_DANGER && !muted && blink;              // বিপদে টানা বাজনা
  bool chirp = state == S_WATCH && !muted && (now % 10000) < 100; // সতর্কে ১০ s-এ বিপ
  digitalWrite(BUZZER_PIN, siren || chirp);
}

void displayBegin() {
  Wire.begin(21, 22);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED পাওয়া যায়নি");
  oled.setTextColor(SSD1306_WHITE);
}

void drawScreen() {
  oled.clearDisplay();
  if (state == S_SAFE)        oled.drawBitmap(0, 0, ST_SAFE, ST_SAFE_W, 18, 1);
  else if (state == S_WATCH)  oled.drawBitmap(0, 0, ST_WATCH, ST_WATCH_W, 18, 1);
  else if (state == S_DANGER) oled.drawBitmap(0, 0, ST_DANGER, ST_DANGER_W, 18, 1);
  else                        oled.drawBitmap(0, 0, ST_FAULT, ST_FAULT_W, 18, 1);
  if (millis() < mutedUntil) oled.drawBitmap(100, 0, W_MUTE, W_MUTE_W, 18, 1);
  oled.setTextSize(2); oled.setCursor(0, 22);
  if (isnan(levelCm)) oled.print("-- cm"); else oled.printf("%.0f cm", levelCm);
  oled.setTextSize(1); oled.setCursor(76, 22); oled.printf("W %.0f", WARN_CM);
  oled.setCursor(76, 32); oled.printf("D %.0f", DANGER_CM);
  if (rateCmH >= FAST_CM_H) oled.drawBitmap(0, 44, W_RISING, W_RISING_W, 18, 1);
  else {
    oled.setCursor(0, 50);
    bool net = WiFi.status() == WL_CONNECTED;
    oled.printf("%+.0f cm/h  %s", rateCmH, net ? "WiFi" : "--");
  }
  oled.display();
}
