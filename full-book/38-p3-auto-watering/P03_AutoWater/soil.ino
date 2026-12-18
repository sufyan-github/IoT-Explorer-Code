// P3 – soil.ino: মাটি মাপা আর মানটি বিশ্বাসযোগ্য কি না যাচাই

bool readSoil() {                          // ঠিক থাকলে true, সন্দেহজনক হলে false
  digitalWrite(SOIL_PWR, HIGH);
  delay(50);
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogRead(SOIL_PIN);
  digitalWrite(SOIL_PWR, LOW);
  lastRaw = s / 16;
  if (lastRaw >= SENSOR_MAX) return false; // মাটির বাইরে বা তার খোলা: সেচ নয়
  soilPct = constrain(map(lastRaw, dryRaw, wetRaw, 0, 100), 0, 100);
  return true;
}
