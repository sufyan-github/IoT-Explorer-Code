// P20 – sms.ino: SIM800L-এর সঙ্গে AT আদেশে কথা, SMS পড়া ও পাঠানো, মালিকের মিসড কল

String rxLine, smsFrom;
bool expectBody = false;

void at(const char *cmd, int waitMs) {        // আদেশ পাঠাও, উত্তর Serial-এ দেখাও
  gsm.println(cmd);
  unsigned long t = millis();
  while (millis() - t < (unsigned long)waitMs)
    while (gsm.available()) Serial.write(gsm.read());
}

void gsmBegin() {
  gsm.begin(9600, SERIAL_8N1, GSM_RX, GSM_TX);
  delay(3000);                                // মডিউল চালু হতে সময় দাও
  at("AT", 500);                              // উত্তর "OK" এলে কথা চলছে
  at("ATE0", 500);                            // আমাদের লেখা ফিরিয়ে না পাঠাতে
  at("AT+CMGF=1", 500);                       // SMS লেখার রূপে (টেক্সট মোড)
  at("AT+CNMI=2,2,0,0,0", 500);               // নতুন SMS সরাসরি তারে পাঠাও, জমিয়ে নয়
  at("AT+CLIP=1", 500);                       // কল এলে কলারের নম্বর জানাও
  at("AT+CMGD=1,4", 1000);                    // সিমে জমে থাকা পুরোনো SMS মুছে দাও
}

String quoted(const String &s) {             // প্রথম "…"-এর ভেতরটা
  int a = s.indexOf('"'), b = s.indexOf('"', a + 1);
  return (a < 0 || b < 0) ? "" : s.substring(a + 1, b);
}

bool isOwner(const String &n) {               // শেষ ১০ অঙ্ক মেলাও: +88017… আর 017… একই
  if (n.length() < 10) return false;
  for (const char *o : OWNERS) {
    String own = o;
    if (own.length() >= 10 && n.endsWith(own.substring(own.length() - 10))) return true;
  }
  return false;
}

void sendSms(const String &to, const String &text) {
  if (smsToday >= SMS_DAY_MAX) { Serial.println("আজকের SMS-সীমা শেষ"); return; }
  smsToday++;
  gsm.print("AT+CMGS=\""); gsm.print(to); gsm.print("\"\r");
  unsigned long t = millis();                 // মডিউল '>' দিলে লেখা পাঠাও
  while (millis() - t < 3000) if (gsm.available() && gsm.read() == '>') break;
  gsm.print(text.substring(0, 159));
  gsm.write(26);                              // Ctrl+Z = "পাঠাও"
  Serial.println("পাঠানো হলো: " + text);
}

void handleSms(const String &from, String body) {
  body.trim(); body.toUpperCase();
  if (!isOwner(from)) { Serial.println("অচেনা নম্বর, উপেক্ষা: " + from); return; }
  lastCmd = body;
  chirp(1);
  String reply;
  int n = (body.length() >= 5 && body[0] == 'L') ? body[1] - '0' : 0;     // L1, L2, L3
  String rest = body.substring(2);
  if (n >= 1 && n <= 3 && (rest == " ON" || rest == " OFF")) {
    setLight(n - 1, rest == " ON", "SMS");
    reply = body + " ok";
  }
  else if (body == "ALL OFF") {
    for (int i = 0; i < 3; i++) setLight(i, false, "SMS");
    reply = "All lights OFF";
  }
  else if (body == "AUTO ON")  { autoMode = true;  reply = "Auto saving ON"; }
  else if (body == "AUTO OFF") { autoMode = false; reply = "Auto saving OFF"; }
  else if (body == "STATUS") reply = statusText();
  else if (body == "REPORT") reply = reportText();
  else reply = "Use: L1 ON, L2 OFF, ALL OFF, AUTO ON/OFF, STATUS, REPORT";
  sendSms(from, reply);
}

void onLine(const String &s) {
  if (expectBody) { expectBody = false; handleSms(smsFrom, s); return; }
  if (s.startsWith("+CMT:")) {                    // পরের লাইনই লেখা
    smsFrom = quoted(s);
    expectBody = true;
  }
  else if (s.startsWith("+CLIP:")) {                                      // কেউ কল করছে
    static unsigned long tCall = 0;
    gsm.println("ATH");                           // কেটে দাও: খরচ নেই
    String n = quoted(s);
    if (isOwner(n) && millis() - tCall > 15000) { // একটি কল = একবার
      tCall = millis();
      setLight(0, !L[0].on, "মিসড কল");
      lastCmd = "CALL"; chirp(2);
    }
  }
  else if (s.startsWith("+CSQ:")) csq = s.substring(6).toInt();           // সংকেত ০–৩১
  else if (s.startsWith("+CREG:")) {              // ১ = নিজের নেটওয়ার্ক, ৫ = রোমিং
    int st = s.substring(s.indexOf(',') + 1).toInt();
    netOk = st == 1 || st == 5;
  }
}

void gsmLoop() {
  while (gsm.available()) {                   // অক্ষর জমিয়ে লাইন বানাও
    char c = gsm.read();
    if (c == '\n') { rxLine.trim(); if (rxLine.length()) onLine(rxLine); rxLine = ""; }
    else if (c != '\r' && rxLine.length() < 200) rxLine += c;
  }
  static unsigned long tAsk = 0, tDay = 0;
  if (millis() - tAsk > 20000) {                  // ২০ s পরপর সংকেত আর নেটওয়ার্ক
    tAsk = millis();
    gsm.println("AT+CSQ"); gsm.println("AT+CREG?");
  }
  if (millis() - tDay > 86400000) { tDay = millis(); smsToday = 0; }   // নতুন দিন
}
