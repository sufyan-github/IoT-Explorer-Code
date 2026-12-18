// অধ্যায় ৫৫ · অনুশীলন I1 – delay() ছাড়া তিনটি কাজ একসঙ্গে
// সংযোগ: লাল 25, সবুজ 26 (২২০ Ω করে) · বাজার 16
const int RED = 25, GREEN = 26, BUZZER = 16;
unsigned long tRed = 0, tGreen = 0, tBeep = 0;

void setup() {
  pinMode(RED, OUTPUT); pinMode(GREEN, OUTPUT); pinMode(BUZZER, OUTPUT);
}

void loop() {
  unsigned long now = millis();
  if (now - tRed >= 300) {              // প্রতি ৩০০ ms লাল উল্টাও
    tRed = now; digitalWrite(RED, !digitalRead(RED));
  }
  if (now - tGreen >= 700) {            // প্রতি ৭০০ ms সবুজ উল্টাও
    tGreen = now; digitalWrite(GREEN, !digitalRead(GREEN));
  }
  if (now - tBeep >= 5000) tBeep = now; // প্রতি ৫ s নতুন বিপ শুরু…
  digitalWrite(BUZZER, now - tBeep < 80);   // …যা ৮০ ms চলে
}
