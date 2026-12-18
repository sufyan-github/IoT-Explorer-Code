// প্রকল্প P17 (অধ্যায় ৫৩) – শক্তি-পরীক্ষা: INA219-এর রেজিস্টার নিজে পড়ে V, mA, mW
// সংযোগ: INA219 VCC → 3V3, GND → GND, SDA → 21, SCL → 22 (OLED-এর সঙ্গে একই I2C)
//        ৫ V অ্যাডাপ্টার + → VIN+ · VIN− → লোড + · লোড − → GND (সব GND এক)
// Serial 115200: প্রতি সেকেন্ডে এক সারি; লাইব্রেরি ছাড়া, ডেটাশিটের রেজিস্টার দিয়ে
#include <Wire.h>

const uint8_t INA_ADDR = 0x40;          // A0 = A1 = GND হলে (ডেটাশিট)
const float R_SHUNT = 0.1;              // মডিউলের R100 = ০.১ Ω

bool inaWrite(uint8_t reg, uint16_t v) {
  Wire.beginTransmission(INA_ADDR);
  Wire.write(reg); Wire.write(v >> 8); Wire.write(v & 0xFF);
  return Wire.endTransmission() == 0;
}

bool inaRead(uint8_t reg, uint16_t &v) {  // আগে রেজিস্টারের ঠিকানা, তারপর ২ বাইট
  Wire.beginTransmission(INA_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission() != 0) return false;
  if (Wire.requestFrom(INA_ADDR, (uint8_t)2) != 2) return false;
  v = (Wire.read() << 8) | Wire.read();
  return true;
}

void scanI2C() {                        // কোন ঠিকানায় কে আছে (অধ্যায় ২২)
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) Serial.printf("I2C যন্ত্র: 0x%02X\n", a);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  scanI2C();                            // INA219 0x40, OLED 0x3C
  uint16_t cfg;
  if (inaRead(0x00, cfg)) Serial.printf("কনফিগ 0x%04X (চালুর মান 0x399F)\n", cfg);
  else Serial.println("INA219 পাওয়া যায়নি: তার আর ঠিকানা দেখো");
  Serial.println("bus_V,shunt_mV,current_mA,power_mW");
}

void loop() {
  uint16_t rs, rb;
  if (inaRead(0x01, rs) && inaRead(0x02, rb)) {
    float shuntMv = (int16_t)rs * 0.01;          // LSB ১০ µV, চিহ্নসহ
    float busV = (rb >> 3) * 0.004;              // বিট ১৫–৩, LSB ৪ mV
    float mA = shuntMv / R_SHUNT;                // ওহমের সূত্র: I = V ÷ R
    float mW = busV * mA;                        // P = V × I
    bool full = abs((int16_t)rs) >= 32000;       // ±৩২০ mV ছুঁয়েছে: মাপের সীমা
    Serial.printf("%.3f,%.2f,%.1f,%.0f%s\n", busV, shuntMv, mA, mW,
                  full ? "  (সীমার বাইরে!)" : "");
  } else {
    Serial.println("পড়া গেল না");
  }
  delay(1000);
}
