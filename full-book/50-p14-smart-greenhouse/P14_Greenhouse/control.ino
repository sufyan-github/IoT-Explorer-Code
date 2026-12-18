// P14 – control.ino: জানালা কতটা খুলবে, পাখা চলবে কি না: অগ্রাধিকারের ক্রমে

int proportional(float t) {                  // ২৭ → ০%, ৩৩ → ১০০%, মাঝে সরলরেখা
  if (t <= T_OPEN) return 0;
  if (t >= T_FULL) return 100;
  return (int)((t - T_OPEN) * 100 / (T_FULL - T_OPEN));
}

void decide() {
  bool fault = millis() - lastGood > 60000;  // ১ মিনিট ভালো মাপ নেই
  int target;
  // ১. ঝড়: সব বন্ধ, হাতের আদেশ সবার ওপরে (তবে ৩০ মিনিটের জন্য)
  if (mode == MD_STORM)          { target = 0;   why = W_MANUAL; fanOn = false; }
  // ২. হাতে খোলা
  else if (mode == MD_HAND_OPEN) { target = 100; why = W_MANUAL; }
  // ৩. সেন্সর নেই: মাঝামাঝি নিরাপদ অবস্থা (রান্নাও নয়, বন্ধও নয়)
  else if (fault)                { target = 50;  why = W_FAULT;  fanOn = false; }
  else {
    // ৪. তাপমাত্রা অনুযায়ী আনুপাতিক খোলা
    target = proportional(tempC); why = W_NORMAL;
    // ৫. স্যাঁতসেঁতে হলে অন্তত একটু খোলা (রোগ কমাতে)
    if (hum >= H_DAMP && target < DAMP_VENT) { target = DAMP_VENT; why = W_DAMP; }
    // ৬. রাতে ঠান্ডা হলে বন্ধ (আর্দ্রতার নিয়মকেও ছাপিয়ে)
    if (light < 10 && tempC < T_COLD) { target = 0; why = W_COLD; }
  }
  // পাখা: দুই সীমা (অধ্যায় ২৫); ঝড় বা সেন্সর-ত্রুটিতে আগেই বন্ধ
  if (mode != MD_STORM && !fault) {
    if (tempC >= FAN_ON) fanOn = true;
    else if (tempC <= FAN_OFF) fanOn = false;
  }
  digitalWrite(RELAY_PIN, fanOn);            // কিটের রিলে: HIGH = চালু
  if (abs(target - ventTarget) >= DEADBAND || target == 0 || target == 100)
    ventTarget = target;                     // ছোট বদলে নড়বে না (মৃত-অঞ্চল)
}

void moveVent() {                        // প্রতি ২০ ms-এ ১°: ধীরে, ঝাঁকুনি ছাড়া
  static unsigned long tStep = 0;
  int goal = map(ventTarget, 0, 100, VENT_CLOSED, VENT_OPEN);
  if (servoDeg != goal && millis() - tStep >= 20) {
    tStep = millis();
    servoDeg += (goal > servoDeg) ? 1 : -1;
    vent.write(servoDeg);
  }
  ventPct = map(servoDeg, VENT_CLOSED, VENT_OPEN, 0, 100);
}
