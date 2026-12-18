// P8 – input.ino: দুই অঞ্চলের সেন্সর, বোতামের ছোট-লম্বা চাপ, Serial-এ কোড বদল

bool stableRead(int pin) {  // ৩৬, ৩৯: দুবার পড়ে মিললে তবে মানি (অধ্যায় ৮)
  int a = digitalRead(pin);
  delayMicroseconds(200);
  return a == digitalRead(pin) ? a : stableRead(pin);
}

void readZones() {
  doorNow = stableRead(IR_PIN) == LOW;     // দরজার IR: বাধা = LOW
  bool before = roomNow;
  roomNow = millis() >= WARMUP_MS && stableRead(PIR_PIN) == HIGH;   // ঘরের PIR
  roomEdge = roomNow && !before;           // এইমাত্র LOW থেকে HIGH
  if (roomEdge) roomHighSince = millis();
}

char readPress() {  // ছাড়ার মুহূর্তে চাপের দৈর্ঘ্য দেখে S, L, H
  static bool down = false;
  static unsigned long tDown = 0, tEdge = 0;
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  if (pressed != down && millis() - tEdge > 30) {
    tEdge = millis(); down = pressed;
    if (down) { tDown = millis(); return 0; }
    unsigned long len = millis() - tDown;
    if (len < 600) return 'S';
    if (len < 2000) return 'L';
    return 'H';
  }
  return 0;
}

void checkSerial() {  // "code SLLS": নতুন কোড (শুধু পাহারা বন্ধ থাকলে)
  if (!Serial.available()) return;
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (!line.startsWith("code ")) return;
  String c = line.substring(5);
  bool ok = state == OFF && c.length() >= 3 && c.length() <= 8;
  for (char ch : c) ok = ok && (ch == 'S' || ch == 'L');
  if (ok) {
    code = c; prefs.putString("code", code);
    Serial.println("নতুন কোড রাখা হলো");
  }
  else Serial.println("হলো না: পাহারা বন্ধ থাকতে হবে, ৩–৮টি S বা L");
}
