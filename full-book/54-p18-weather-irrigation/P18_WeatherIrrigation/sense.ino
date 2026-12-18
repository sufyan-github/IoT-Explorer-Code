// P18 – sense.ino: মাটি আর বৃষ্টি (শুধু মাপার সময় বিদ্যুৎ), তাপ

const int RAIN_WET_RAW = 2500;              // এর কম = বোর্ডে পানি; নিজে মেপে বসাও

void readSensors() {
  digitalWrite(SENSOR_PWR, HIGH); delay(20);  // দুই সেন্সরের বিদ্যুৎ একসঙ্গে
  long s = 0, r = 0;
  for (int i = 0; i < 16; i++) {
    s += analogRead(SOIL_PIN);
    r += analogRead(RAIN_PIN);
  }
  digitalWrite(SENSOR_PWR, LOW);            // সারাক্ষণ চালু রাখলে ক্ষয় হয়
  int soilRaw = s / 16;
  rainRaw = r / 16;
  if (soilRaw < 50) soilPct = -1;           // প্রায় ০ = তার খোলা বা ছোট
  else soilPct = constrain(map(soilRaw, soilDryRaw, soilWetRaw, 0, 100), 0, 100);
  rainNow = rainRaw < RAIN_WET_RAW;
  if (rainNow) lastRainMs = millis();

  float t = dht.readTemperature();
  if (!isnan(t) && t > -5 && t < 55) {      // অসম্ভব মান বাদ
    tempC = t;
    tMin = min(tMin, t);                    // আজকের সর্বনিম্ন
    tMax = max(tMax, t);                    // আজকের সর্বোচ্চ
  }
}
