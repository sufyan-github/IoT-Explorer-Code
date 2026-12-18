// P13 – power.ino: ব্যাটারি আর প্যানেলের ভোল্টেজ, শক্তির ধাপ

float readVolts(int pin, float ratio) {    // ৮টি মাপের গড়, মিলিভোল্টে (অধ্যায় ৩০)
  uint32_t mv = 0;
  for (int i = 0; i < 8; i++) mv += analogReadMilliVolts(pin);
  return mv / 8.0 / 1000.0 * ratio;
}

float readBattery() { return readVolts(BATT_PIN, 2.0); }        // ১০০k + ১০০k
float readPanel() {                                             // ১০০k + ৪৭k
  return readVolts(PANEL_PIN, (100.0 + 47.0) / 47.0);
}

int levelFor(float v, int last) {             // প্রথম যে ধাপের সীমা পার হয়
  for (int i = 0; i < N_LEVELS; i++) {
    float need = LEVELS[i].minV + (i < last ? UP_GAP : 0);   // ওঠা কঠিন, নামা সহজ
    if (v >= need) return i;
  }
  return N_LEVELS - 1;
}
