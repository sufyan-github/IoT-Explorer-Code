// অধ্যায় ২৩ – সংকেতের ভাষা: বোতাম চেপে পাঁচ রকম বিপ-নকশা (delay ছাড়া)
// সংযোগ: বাজার S → GPIO 16, "−" → GND · বোতাম: GPIO 17 ↔ GND (ভেতরের পুল-আপ)
//        Serial Monitor: 115200 baud
const int BUZZER_PIN = 16, BUTTON_PIN = 17;

// প্রতিটি নকশা: বাজা, থামা, বাজা, থামা … (মিলিসেকেন্ডে), শেষে 0
const unsigned int P_INFO[]   = {100, 1900, 0};                  // একক বিপ
const unsigned int P_WARN[]   = {100, 150, 100, 1650, 0};        // জোড়া বিপ
const unsigned int P_DANGER[] = {80, 80, 0};                     // টানা দ্রুত বিপ
const unsigned int P_SOS[]    = {150, 150, 150, 150, 150, 450,   // S = · · ·
                                 450, 150, 450, 150, 450, 450,   // O = − − −
                                 150, 150, 150, 150, 150, 1500,  // S = · · ·
                                 0};
const unsigned int* PATTERNS[] = {nullptr, P_INFO, P_WARN, P_DANGER, P_SOS};
const char* NAMES[] = {"নীরব", "তথ্য: একটি বিপ", "সতর্কতা: জোড়া বিপ",
                       "বিপদ: দ্রুত বিপ", "SOS (মোর্স কোড)"};
const int MODES = 5;

int mode = 0;                       // এখন কোন নকশা
int step = 0;                       // নকশার কোন ঘরে আছি (জোড় ঘর = বাজা)
unsigned long stepStart = 0;        // এই ঘর কখন শুরু হলো
int lastReading = HIGH, stableState = HIGH;
unsigned long lastChange = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.println("বোতাম চাপলে পরের নকশা। এখন: নীরব");
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);     // অধ্যায় ১৪-এর ডিবাউন্স
  if (reading != lastReading) { lastChange = millis(); lastReading = reading; }
  if (millis() - lastChange > 30 && reading != stableState) {
    stableState = reading;
    if (stableState == LOW) {                // নতুন চাপ
      mode = (mode + 1) % MODES;
      step = 0;
      stepStart = millis();
      Serial.printf("নকশা %d: %s\n", mode, NAMES[mode]);
    }
  }

  if (mode == 0) { digitalWrite(BUZZER_PIN, LOW); return; }

  const unsigned int* p = PATTERNS[mode];
  if (millis() - stepStart >= p[step]) {     // এই ঘরের সময় শেষ?
    step++;
    if (p[step] == 0) step = 0;              // শেষে পৌঁছালে আবার শুরু
    stepStart = millis();
  }
  digitalWrite(BUZZER_PIN, (step % 2 == 0) ? HIGH : LOW);
}
