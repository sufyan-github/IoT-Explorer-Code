// P17 – guard.ino: অবস্থা, বেশি বিদ্যুতে কাটা (ফেরানো যায় এমন ফিউজ), ভুলে চালু

void setRelay(bool on) {
  relayOn = on;
  digitalWrite(RELAY_PIN, on ? HIGH : LOW); // কিটের রিলে: HIGH = চালু (অধ্যায় ২৫)
}

void resetTrip() {                          // মানুষ লোড দেখে নিশ্চিত হলে তবেই
  state = P_NONE; peakMa = 0;
  setRelay(true);
  Serial.println("আবার চালু করা হলো");
}

void guard(unsigned long now) {
  static unsigned long overSince = 0;
  if (state == P_TRIP) return;              // কাটা থাকে, যতক্ষণ না কেউ ফেরায়
  if (mA > TRIP_MA) {                       // বেশি বিদ্যুৎ: ক্ষণিকের ঝাঁকুনি কি না
    if (!overSince) overSince = now;
    if (now - overSince >= TRIP_MS) {
      setRelay(false);
      state = P_TRIP; tripAt = now; overSince = 0; leftOn = false;
      Serial.printf("কেটে দিয়েছি: %.0f mA (সীমা %.0f)\n", mA, TRIP_MA);
      return;
    }
  } else overSince = 0;

  PState old = state;
  if (!relayOn) state = P_CUT;
  else if (mW < NONE_MW) state = P_NONE;
  else if (mW >= ON_MW) state = P_ON;
  else if (old == P_ON && mW > ON_MW * 0.8) state = P_ON;   // নামার সময় ২০% ফাঁক
  else state = P_STBY;

  if (state == P_ON && old != P_ON) onSince = now;
  leftOn = state == P_ON && now - onSince >= LEFT_ON_MS;
  if (state != old)
    Serial.printf("অবস্থা %d → %d · %.0f mW · %.1f Wh\n", old, state, mW, energyWh);
}
