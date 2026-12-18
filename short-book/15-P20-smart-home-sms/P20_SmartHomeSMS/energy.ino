// P20 – energy.ino: বিদ্যুৎ বাঁচানোর তিন নিয়ম, খরচ আর সাশ্রয়ের হিসাব, বার্তার লেখা

void ruleOff(int i, const char *why) {
  setLight(i, false, why);
  L[i].forgot = true; L[i].offAt = millis();    // না থামালে হয়তো জ্বলেই থাকত
}

void rules(unsigned long now) {
  if (!autoMode) return;
  // নিয়ম ১ · উপস্থিতি: বসার ঘর ফাঁকা EMPTY_MS ধরে → বাতি ১ বন্ধ
  if (L[0].on && pirReady && now - lastMotion > EMPTY_MS) ruleOff(0, "ঘর ফাঁকা");
  // নিয়ম ২ · দিনের আলো: জানালার আলো যত বেশি, টেবিল-বাতি তত মৃদু; যথেষ্ট আলোয় বন্ধ
  if (L[1].on) {
    if (lightPct >= DAY_FULL) ruleOff(1, "দিনের আলো যথেষ্ট");
    else { L[1].duty = map(lightPct, 0, DAY_FULL, 255, 60); apply(L[1]); }
  }
  // নিয়ম ৩ · বারান্দা: শুধু অন্ধকারে, আর টানা NIGHT_MAX_MS-এর বেশি নয়
  static unsigned long l3Since = 0;
  if (!L[2].on) l3Since = now;
  else if (lightPct >= DAY_ON) ruleOff(2, "দিন হয়েছে");
  else if (now - l3Since > NIGHT_MAX_MS) ruleOff(2, "৪ ঘণ্টা পেরিয়েছে");
}

void addEnergy(unsigned long dtMs) {          // শক্তি (Wh) = ক্ষমতা (W) × সময় (ঘণ্টা)
  double h = dtMs / 3600000.0;
  for (Light &l : L) {
    if (l.on) {
      double frac = l.dimmable ? l.duty / 255.0 : 1.0;
      l.wh += l.watts * frac * h;
      l.savedWh += l.watts * (1 - frac) * h;    // মৃদু করে বাঁচল
    } else if (l.forgot && millis() - l.offAt < FORGOT_MAX_MS) {
      l.savedWh += l.watts * h;                 // নিয়ম না থাকলে জ্বলত, ধরা হলো
    }
  }
}

void resetCount() {
  for (Light &l : L) { l.wh = l.savedWh = 0; l.forgot = false; }
  countSince = millis();
}

double totalWh() { double s = 0; for (Light &l : L) s += l.wh; return s; }
double totalSaved() { double s = 0; for (Light &l : L) s += l.savedWh; return s; }

String statusText() {                          // SMS-এ যায়, তাই ইংরেজি অক্ষরে (১৬০-এর মধ্যে)
  String s;
  for (Light &l : L) {
    s += String(l.name) + (l.on ? " ON" : " OFF");
    if (l.on && l.dimmable && l.duty < 255) s += " " + String(l.duty * 100 / 255) + "%";
    s += ", ";
  }
  s += "Auto " + String(autoMode ? "ON" : "OFF");
  s += ", Room " + String(millis() - lastMotion < 60000 ? "busy" : "empty");
  s += ", Light " + String(lightPct) + "%";
  return s;
}

String reportText() {
  double hrs = (millis() - countSince) / 3600000.0;
  double used = totalWh(), saved = totalSaved();
  String s = "In " + String(hrs, 1) + " h: used " + String(used, 1) + " Wh";
  s += ", saved " + String(saved, 1) + " Wh";
  if (used + saved > 0) s += " (" + String((int)(saved * 100 / (used + saved))) + "%)";
  double tk30 = saved / hrs * 720 / 1000 * TK_PER_KWH;   // ৩০ দিন = ৭২০ ঘণ্টা
  if (hrs > 0.5) s += ". 30 days: save ~Tk " + String(tk30, 0);
  return s;
}
