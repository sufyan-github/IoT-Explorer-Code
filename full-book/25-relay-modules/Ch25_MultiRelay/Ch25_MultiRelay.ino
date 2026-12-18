// অধ্যায় ২৫ – ৪-চ্যানেল রিলে মডিউল: Serial Monitor থেকে আলাদা আলাদা নিয়ন্ত্রণ
// সংযোগ (JD-VCC জাম্পার খোলা): ইনপুট-সারির VCC → 3V3, GND → GND,
//        IN1 → 23, IN2 → 25, IN3 → 26, IN4 → 27 · JD-VCC → VIN, পাশের GND → GND
//        (এই উদাহরণে LED-এর পিনগুলো রিলের জন্য নেওয়া হয়েছে) · Serial: 115200, "Newline"
const int N = 4;                    // ২-চ্যানেলে 2, ৮-চ্যানেলে 8 (আর পিন বাড়াও)
const int RELAY_PINS[N] = {23, 25, 26, 27};
const bool ACTIVE_LOW = true;       // সাধারণ ২/৪/৮-চ্যানেল মডিউল: LOW দিলে চালু
bool state[N];

void relaySet(int ch, bool on) {
  state[ch] = on;
  digitalWrite(RELAY_PINS[ch], (on != ACTIVE_LOW) ? HIGH : LOW);
}

void printStatus() {
  for (int i = 0; i < N; i++)
    Serial.printf("রিলে %d: %s   ", i + 1, state[i] ? "চালু" : "বন্ধ");
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < N; i++) {
    pinMode(RELAY_PINS[i], OUTPUT);
    relaySet(i, false);             // সব বন্ধ দিয়ে শুরু
  }
  Serial.println("লেখো: 1–4 = ওই রিলে উল্টাও, a = সব চালু, o = সব বন্ধ, s = অবস্থা");
}

void loop() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  if (cmd.length() == 0) return;
  char c = cmd.charAt(0);
  if (c >= '1' && c < '1' + N) {
    int ch = c - '1';
    relaySet(ch, !state[ch]);       // উল্টে দাও
  } else if (c == 'a') {
    for (int i = 0; i < N; i++) { relaySet(i, true); delay(100); }   // একে একে, একসঙ্গে নয়
  } else if (c == 'o') {
    for (int i = 0; i < N; i++) relaySet(i, false);
  } else if (c != 's') {
    Serial.println("বুঝিনি। 1–4, a, o বা s লেখো।");
    return;
  }
  printStatus();
}
