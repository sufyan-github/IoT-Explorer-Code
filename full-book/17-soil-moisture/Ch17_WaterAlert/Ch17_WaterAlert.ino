// অধ্যায় ১৭ – টবের গাছের "পানি দাও" বাতি (তিন LED, দুই সীমা)
// সংযোগ: VCC → GPIO 14, GND → GND, AO → GPIO 32
//        লাল LED GPIO 25, সবুজ LED GPIO 26, হলুদ LED GPIO 27 (প্রতিটি ২২০ Ω দিয়ে, অধ্যায় ১৩)
const int POWER_PIN = 14;
const int SOIL_PIN  = 32;
const int RED_PIN = 25, GREEN_PIN = 26, YELLOW_PIN = 27;

int dryRaw = 3900, wetRaw = 1500;        // নিজের মাপ বসাও
const int THIRSTY_BELOW = 30;            // ৩০%-এর নিচে নামলে "পানি দাও"
const int OK_ABOVE      = 40;            // ৪০%-এর ওপরে উঠলে আবার "ঠিক আছে"
const int SOGGY_ABOVE   = 85;            // ৮৫%-এর ওপরে "বেশি ভেজা"
bool thirsty = false;

int moisturePercent() {
  digitalWrite(POWER_PIN, HIGH);
  delay(50);
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(SOIL_PIN);
  digitalWrite(POWER_PIN, LOW);
  return constrain(map(sum / 16, dryRaw, wetRaw, 0, 100), 0, 100);
}

void showLeds(bool red, bool green, bool yellow) {
  digitalWrite(RED_PIN, red);
  digitalWrite(GREEN_PIN, green);
  digitalWrite(YELLOW_PIN, yellow);
}

void setup() {
  Serial.begin(115200);
  pinMode(POWER_PIN, OUTPUT);
  pinMode(RED_PIN, OUTPUT); pinMode(GREEN_PIN, OUTPUT); pinMode(YELLOW_PIN, OUTPUT);
}

void loop() {
  int m = moisturePercent();
  if (!thirsty && m < THIRSTY_BELOW) thirsty = true;    // দুই সীমা: কাঁপুনি নেই
  if (thirsty && m > OK_ABOVE)       thirsty = false;

  if (thirsty)               showLeds(true, false, false);   // লাল: পানি দাও
  else if (m > SOGGY_ABOVE)  showLeds(false, false, true);   // হলুদ: বেশি ভেজা
  else                       showLeds(false, true, false);   // সবুজ: ঠিক আছে
  const char *say = thirsty ? "পানি দাও" : (m > SOGGY_ABOVE ? "বেশি ভেজা" : "ঠিক আছে");
  Serial.printf("আর্দ্রতা %d%%  →  %s\n", m, say);
  delay(10000);
}
