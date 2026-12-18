// P12 – rules.ino: ইনপুট পড়া, নিজে চলার নিয়ম, হাতের আদেশ, মোড, দরজা

void readInputs() {
  static bool lastPir = false;
  static unsigned long tDht = 0;
  int a = digitalRead(PIR_PIN);              // ৩৯: শুধু-ইনপুট, দুবার পড়ে (অধ্যায় ৮)
  delayMicroseconds(200);
  bool pir = (a == digitalRead(PIR_PIN)) ? a : lastPir;
  if (pir && !lastPir) {                     // উত্থান = নতুন নড়াচড়া (অধ্যায় ৪৩)
    lastMotion = millis();
    if (mode == M_AWAY && millis() > armAt) {
      alertUntil = millis() + 30000;         // ৩০ s সতর্কতা
      logEvent("ALERT motion");
    }
  }
  lastPir = pir;
  if (millis() - tDht >= 2000) {
    tDht = millis();
    float t = dht.readTemperature();
    if (!isnan(t)) tempC = t;
  }
}

bool autoLight() {                           // নিজে: নড়াচড়ার পর ২ মিনিট
  if (mode == M_AWAY || lastMotion == 0) return false;
  return millis() - lastMotion < LIGHT_HOLD_MS;
}

bool autoFan() {                             // নিজে: দুই সীমা (অধ্যায় ২৫)
  if (mode == M_AWAY || isnan(tempC)) return false;
  if (tempC >= FAN_ON_C) return true;
  if (tempC <= FAN_OFF_C) return false;
  return fan.on;                             // মাঝখানে: যেমন আছে
}

bool decide(Device &d, bool autoWant) {      // হাতের আদেশ আগে, তবে সাময়িক
  if (d.cmd != C_AUTO && millis() - d.cmdAt > OVERRIDE_MS) {
    d.cmd = C_AUTO;
    logEvent(d.name[0] == 'l' ? "light auto" : "fan auto");
  }
  if (d.cmd == C_ON) return true;
  if (d.cmd == C_OFF) return false;
  return autoWant;
}

void setDevice(Device &d, bool on) {         // অবস্থা বদল আর চালু-সময়ের হিসাব
  if (on == d.on) return;
  if (on) d.onSince = millis(); else d.onMs += millis() - d.onSince;
  d.on = on;
  char w[16]; snprintf(w, sizeof(w), "%s %s", d.name, on ? "on" : "off");
  logEvent(w);
}

unsigned long onTime(Device &d) { return d.onMs + (d.on ? millis() - d.onSince : 0); }

void command(Device &d, Cmd c) { d.cmd = c; d.cmdAt = millis(); }

void setDoor(bool open) {
  doorOpen = open;
  door.write(open ? DOOR_OPEN : DOOR_CLOSED);
  logEvent(open ? "door open" : "door close");
}

void setMode(Mode m) {
  mode = m;
  light.cmd = fan.cmd = C_AUTO;              // নতুন মোডে সব আবার নিজে
  alertUntil = 0;
  if (m != M_HOME && doorOpen) setDoor(false);   // রাত আর বাইরে: দরজা বন্ধ
  if (m == M_AWAY) armAt = millis() + EXIT_MS;   // বের হওয়ার সময়
  prefs.putInt("mode", m);
  logEvent(m == M_HOME ? "mode home" : m == M_NIGHT ? "mode night" : "mode away");
}

void applyOutputs() {
  unsigned long now = millis();
  setDevice(light, decide(light, autoLight()));
  setDevice(fan, decide(fan, autoFan()));
  analogWrite(LED_LIGHT, light.on ? (mode == M_NIGHT ? NIGHT_DUTY : 255) : 0);
  digitalWrite(RELAY_PIN, fan.on);           // কিটের রিলে: HIGH = চালু
  bool slow = (now / 1000) % 2;
  digitalWrite(LED_HOME, mode == M_HOME || (mode == M_NIGHT && slow));
  bool alert = now < alertUntil, fast = (now / 150) % 2;
  digitalWrite(LED_ALERT, alert && fast);
  digitalWrite(BUZZER_PIN, alert && fast && (now / 1000) % 3 == 0);
}

char readPress() {                           // ছাড়ার মুহূর্তে: ছোট S, লম্বা L
  static bool down = false;
  static unsigned long tDown = 0, tEdge = 0;
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  if (pressed != down && millis() - tEdge > 30) {
    tEdge = millis(); down = pressed;
    if (down) { tDown = millis(); return 0; }
    return (millis() - tDown < 600) ? 'S' : 'L';
  }
  return 0;
}
