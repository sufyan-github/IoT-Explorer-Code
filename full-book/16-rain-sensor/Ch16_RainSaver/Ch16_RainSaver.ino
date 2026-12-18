// অধ্যায় ১৬ – ক্ষয় কমাতে শুধু মাপার সময় সেন্সর চালু
// সংযোগ: কন্ট্রোল বোর্ডের VCC → GPIO 14 (3V3-এর বদলে), GND → GND, AO → GPIO 35
const int POWER_PIN = 14;      // সেন্সরের বিদ্যুৎ এই পিন থেকে
const int RAIN_PIN  = 35;
const unsigned long INTERVAL_MS = 10000;   // প্রতি ১০ সেকেন্ডে একবার মাপা

const int RAIN_ON  = 2800;     // মান এর নিচে নামলে "বৃষ্টি শুরু"
const int RAIN_OFF = 3400;     // মান এর ওপরে উঠলে "বৃষ্টি শেষ"
bool raining = false;

int readRain() {
  digitalWrite(POWER_PIN, HIGH);         // সেন্সর চালু
  delay(100);                            // স্থির হওয়ার সময়
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(RAIN_PIN);
  digitalWrite(POWER_PIN, LOW);          // সঙ্গে সঙ্গে বন্ধ
  return sum / 16;
}

void setup() {
  Serial.begin(115200);
  pinMode(POWER_PIN, OUTPUT);
  digitalWrite(POWER_PIN, LOW);
}

void loop() {
  int raw = readRain();
  if (!raining && raw < RAIN_ON)  { raining = true;  Serial.println("বৃষ্টি শুরু"); }
  if (raining && raw > RAIN_OFF)  { raining = false; Serial.println("বৃষ্টি শেষ"); }
  Serial.printf("raw=%d  অবস্থা: %s\n", raw, raining ? "বৃষ্টি" : "শুকনো");
  delay(INTERVAL_MS);                    // বাকি সময় সেন্সর বিদ্যুৎহীন
}
