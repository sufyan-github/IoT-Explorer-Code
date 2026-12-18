// P1 – sensors.ino: তিন সেন্সর পড়া, যাচাই, আর দুটি হিসাব (অনুভূত তাপ, শিশিরাঙ্ক)

float dewPoint(float t, float rh) {                        // ম্যাগনাস সূত্র
  const float b = 17.625, c = 243.04;
  float g = log(rh / 100.0) + b * t / (c + t);
  return c * g / (b - g);
}

const char *heatLevel(float hi) {                          // NWS-এর স্তর, °C-তে
  if (isnan(hi)) return "--";
  if (hi >= 52) return "extreme";
  if (hi >= 39) return "danger";
  if (hi >= 32) return "x-caution";
  if (hi >= 27) return "caution";
  return "ok";
}

void readDht() {
  float t = dht.readTemperature(), h = dht.readHumidity();
  if (isnan(t + h) || t < 0 || t > 50 || h < 5 || h > 95) { dhtErrors++; return; }
  tempC = t; hum = h;
  feelsC = dht.computeHeatIndex(t, h, false);             // লাইব্রেরি: NWS-এর হিসাব
  dewC = dewPoint(t, h);
}

void readLight() {                                         // EMA দিয়ে মসৃণ (অধ্যায় ৩০)
  float pct = (analogRead(LDR_PIN) - LIGHT_DARK) * 100.0 / (LIGHT_BRIGHT - LIGHT_DARK);
  pct = constrain(pct, 0, 100);
  lightPct = 0.2 * pct + 0.8 * lightPct;
}

void readRain() {                                          // শুধু মাপার সময় বিদ্যুৎ (অধ্যায় ১৬)
  digitalWrite(RAIN_PWR, HIGH);
  delay(50);
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogRead(RAIN_PIN);
  digitalWrite(RAIN_PWR, LOW);
  rainPct = constrain(map(s / 16, RAIN_DRY, RAIN_WET, 0, 100), 0, 100);
}
