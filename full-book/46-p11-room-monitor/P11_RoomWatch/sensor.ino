// P11 – sensor.ino: DHT11 পড়া, যাচাই, সংশোধন, ৫ মিনিটের গড়, ২৪ ঘণ্টার ইতিহাস

float sumT = 0, sumH = 0;
int nSum = 0;

void sensorBegin() {
  dht.begin();
  hOffset = prefs.getFloat("hoff", 0);        // P11_SaltCheck-এ মাপা সংশোধন
  Serial.printf("আর্দ্রতার সংশোধন %+.1f%%\n", hOffset);
}

bool readSensor() {                            // ভুল বা অসম্ভব মান বাদ
  float t = dht.readTemperature(), h = dht.readHumidity();
  if (isnan(t) || isnan(h) || t < 0 || t > 50 || h < 5 || h > 95) {
    dhtErrors++;
    return false;
  }
  tempC = t;
  hum = constrain(h + hOffset, 0, 100);
  lastGood = millis();
  return true;
}

void addSample() { sumT += tempC; sumH += hum; nSum++; }

void logPoint() {                              // ৫ মিনিটের গড় এক বিন্দু হিসেবে
  if (nSum == 0) return;                       // এই ৫ মিনিটে একটিও ভালো মাপ নেই
  histT[histHead] = lround(sumT / nSum * 10);
  histH[histHead] = lround(sumH / nSum * 10);
  histHead = (histHead + 1) % HIST_N;          // বৃত্তাকার: পুরোনোটির জায়গায় নতুন
  if (histCount < HIST_N) histCount++;
  sumT = sumH = 0; nSum = 0;
}

int histIndex(int i) {                         // i = ০ সবচেয়ে পুরোনো
  return (histHead - histCount + i + HIST_N) % HIST_N;
}

int riskMinutes() {                  // শেষ ২৪ ঘণ্টায় RISK_H-এর ওপরে কত মিনিট
  int n = 0;
  for (int i = 0; i < histCount; i++)
    if (histH[histIndex(i)] >= RISK_H * 10) n++;
  return n * 5;
}
