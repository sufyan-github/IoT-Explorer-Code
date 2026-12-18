// অধ্যায় ২৯ – এক বোতামে তিন ভাষা: ক্লিক, ডাবল-ক্লিক, লং-প্রেস → বাতির মোড (স্টেট মেশিন)
// সংযোগ: বোতাম GPIO 17 ↔ GND · লাল LED GPIO 25 → ২২০ Ω → LED → GND · Serial: 115200
const int BUTTON_PIN = 17, LED_PIN = 25;
const unsigned long DEBOUNCE_MS = 30, LONG_MS = 800, DOUBLE_MS = 350;

enum Gesture { NONE, CLICK, DOUBLE, LONG_PRESS };
enum BtnState { IDLE, PRESSED, WAIT_SECOND, SECOND_PRESSED, LONG_HELD };
enum Mode { OFF, ON, BLINK, BREATHE };
const char* MODE_NAMES[] = {"বন্ধ", "জ্বলন্ত", "মিটমিট", "শ্বাস-নেওয়া"};

BtnState bs = IDLE;
Mode mode = OFF;
unsigned long tEvent = 0;                       // শেষ চাপ বা ছাড়ার সময়
int stable = HIGH, lastRead = HIGH;
unsigned long tChange = 0;

bool readPressed() {                            // অধ্যায় ১৪-এর ডিবাউন্স
  int r = digitalRead(BUTTON_PIN);
  if (r != lastRead) { lastRead = r; tChange = millis(); }
  if (millis() - tChange > DEBOUNCE_MS) stable = r;
  return stable == LOW;
}

Gesture updateButton() {                        // বোতামের স্টেট মেশিন
  bool down = readPressed();
  unsigned long now = millis();
  switch (bs) {
    case IDLE:
      if (down) { bs = PRESSED; tEvent = now; }
      break;
    case PRESSED:
      if (!down) { bs = WAIT_SECOND; tEvent = now; }
      else if (now - tEvent > LONG_MS) { bs = LONG_HELD; return LONG_PRESS; }
      break;
    case WAIT_SECOND:
      if (down) { bs = SECOND_PRESSED; }
      else if (now - tEvent > DOUBLE_MS) { bs = IDLE; return CLICK; }
      break;
    case SECOND_PRESSED:
      if (!down) { bs = IDLE; return DOUBLE; }
      break;
    case LONG_HELD:
      if (!down) bs = IDLE;
      break;
  }
  return NONE;
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("ক্লিক = পরের মোড · ডাবল-ক্লিক = আগের মোড · লং-প্রেস = বন্ধ");
}

void loop() {
  Gesture g = updateButton();
  if (g == CLICK)       mode = (Mode)((mode + 1) % 4);
  else if (g == DOUBLE) mode = (Mode)((mode + 3) % 4);
  else if (g == LONG_PRESS) mode = OFF;
  if (g != NONE) Serial.printf("%s → মোড: %s\n", g == CLICK ? "ক্লিক" :
                   g == DOUBLE ? "ডাবল-ক্লিক" : "লং-প্রেস", MODE_NAMES[mode]);

  unsigned long t = millis();                   // বাতির স্টেট মেশিন
  switch (mode) {
    case OFF:     analogWrite(LED_PIN, 0); break;
    case ON:      analogWrite(LED_PIN, 255); break;
    case BLINK:   analogWrite(LED_PIN, (t / 250) % 2 ? 255 : 0); break;
    case BREATHE: analogWrite(LED_PIN, (int)(127.5 * (1 - cos(t / 1000.0 * PI)))); break;
  }
}
