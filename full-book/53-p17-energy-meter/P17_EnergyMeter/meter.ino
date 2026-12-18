// P17 – meter.ino: INA219-এর রেজিস্টার (লাইব্রেরি ছাড়া), V-I-P, শক্তি যোগ, টাকা

const uint8_t INA_ADDR = 0x40;

bool inaWrite(uint8_t reg, uint16_t v) {
  Wire.beginTransmission(INA_ADDR);
  Wire.write(reg); Wire.write(v >> 8); Wire.write(v & 0xFF);
  return Wire.endTransmission() == 0;
}

bool inaRead(uint8_t reg, uint16_t &v) {
  Wire.beginTransmission(INA_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission() != 0) return false;
  if (Wire.requestFrom(INA_ADDR, (uint8_t)2) != 2) return false;
  v = (Wire.read() << 8) | Wire.read();
  return true;
}

bool inaBegin() {                           // ৩২ V, ±৩২০ mV, ১৬টি মাপের গড়, অবিরাম
  // 0x3E67 = BRNG 1 · PG 11 · BADC 1100 · SADC 1100 · MODE 111 (প্রতিটি ৮.৫ ms)
  uint16_t back;
  return inaWrite(0x00, 0x3E67) && inaRead(0x00, back) && back == 0x3E67;
}

bool readMeter() {
  uint16_t rs, rb;
  if (!inaRead(0x01, rs) || !inaRead(0x02, rb)) { mA = mW = 0; return false; }
  busV = (rb >> 3) * 0.004;                 // লোডের দিকের ভোল্টেজ
  mA = (int16_t)rs * 0.01 / R_SHUNT;        // ১০ µV × মান ÷ ০.১ Ω
  mW = busV * mA;
  if (mA > peakMa) peakMa = mA;
  return true;
}

void addEnergy(unsigned long dtMs) {        // শক্তি = ক্ষমতা × সময়, ছোট ছোট টুকরোয়
  if (mW <= 0) return;
  double wh = mW / 1000.0 * dtMs / 3600000.0;
  energyWh += wh;
  if (state == P_STBY) standbyWh += wh;     // কাজ ছাড়া খরচ
}

float hoursCounted() { return hoursBase + (millis() - countSince) / 3600000.0; }

float monthTk() {                           // এই হারে চললে ৩০ দিনে কত টাকা
  float h = hoursCounted();
  if (h < 0.05) return NAN;                 // ৩ মিনিটের কম তথ্যে অনুমান নয়
  return energyWh / h * 720 / 1000 * tkPerKwh;
}

void resetCount() {
  energyWh = standbyWh = 0; peakMa = 0; hoursBase = 0; countSince = millis();
  prefs.putDouble("wh", 0); prefs.putDouble("sbwh", 0); prefs.putFloat("h", 0);
}
