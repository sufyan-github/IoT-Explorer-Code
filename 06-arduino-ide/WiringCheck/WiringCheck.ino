// WiringCheck – ছোট বই: প্রতিটি প্রকল্পের তার ধাপে ধাপে পরীক্ষা (অধ্যায় ৬.৯)
// কোনো লাইব্রেরি লাগে না। Serial Monitor: 115200, "Newline"।
// একটি আদেশ লিখে Enter দাও; উত্তর দেখে মিলিয়ে নাও। "help" দিলে তালিকা।
// পিনগুলো বইয়ের পিন-ম্যাপের (অধ্যায় ৩.৪); কোনো প্রকল্পের ব্যতিক্রম
// (P19: 18, 32, 35 · P20: 32, 33) আলাদা আদেশে আছে।
#include <Wire.h>

const int LED_R = 25, LED_G = 26, LED_Y = 27;     // RGB মডিউলেও একই
const int BUZZER = 16, BUTTON = 17, SERVO = 13;
const int LDR = 34, PIR = 39, IR = 36;
const int RAIN = 35, SOIL = 32, SENS_PWR = 14;    // বৃষ্টি/মাটির VCC
const int TRIG = 18, ECHO = 19, DHT = 4;
const int RELAY = 23, OW = 18;                    // OW: DS18B20 (P19)
const int PH = 35, TURB = 32, TDS = 33;           // P19
const int GSM_RX = 32, GSM_TX = 33;               // P20
HardwareSerial gsm(2);

void beep(int n) {
  for (int i = 0; i < n; i++) {
    digitalWrite(BUZZER, HIGH); delay(80);
    digitalWrite(BUZZER, LOW); delay(150);
  }
}

int mv(int pin) {                                 // ১৬ বার পড়ে গড়, মিলিভোল্টে
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogReadMilliVolts(pin);
  return s / 16;
}

// প্রতিটি পড়া ৫ বার দেখায়, আধা সেকেন্ড পরপর
void watch(const char *name, int pin, bool analog) {
  for (int i = 0; i < 10; i++) {
    Serial.printf("%s (GPIO %d): ", name, pin);
    if (analog) Serial.printf("%d  (%d mV)\n",
                              analogRead(pin), mv(pin));
    else Serial.println(digitalRead(pin) ? "HIGH" : "LOW");
    delay(500);
  }
}

// ---- সার্ভো: লাইব্রেরি ছাড়া, ৫০ Hz PWM ----
void servoTo(int deg) {
  int us = map(deg, 0, 180, 500, 2400);           // পালসের দৈর্ঘ্য
  ledcWrite(SERVO, (long)us * 16383 / 20000);     // ১৪-বিট, ২০ ms
}

// ---- HC-SR04 ----
float distCm() {
  digitalWrite(TRIG, LOW); delayMicroseconds(3);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 30000);
  return us ? us / 58.0 : -1;
}

// ---- DHT11: নিজে পড়া (৪০ বিট) ----
bool dhtRead(int &t, int &h) {
  uint8_t d[5] = {0};
  pinMode(DHT, OUTPUT); digitalWrite(DHT, LOW); delay(20);
  pinMode(DHT, INPUT_PULLUP);
  noInterrupts();
  bool ok = pulseIn(DHT, LOW, 1000) > 0;         // সেন্সরের "আছি"
  for (int i = 0; ok && i < 40; i++) {
    unsigned long hi = pulseIn(DHT, HIGH, 1000);  // ২৬ µs = ০, ৭০ µs = ১
    if (!hi) ok = false;
    if (hi > 45) d[i / 8] |= 0x80 >> (i % 8);
  }
  interrupts();
  if (!ok || (uint8_t)(d[0] + d[1] + d[2] + d[3]) != d[4]) return false;
  h = d[0]; t = d[2];
  return true;
}

// ---- DS18B20: 1-Wire, শুধু "আছে কি না" আর তাপ ----
bool owReset() {
  pinMode(OW, OUTPUT); digitalWrite(OW, LOW); delayMicroseconds(480);
  pinMode(OW, INPUT); delayMicroseconds(70);
  bool here = digitalRead(OW) == LOW;
  delayMicroseconds(410);
  return here;
}

void owBit(bool b) {
  noInterrupts();
  pinMode(OW, OUTPUT); digitalWrite(OW, LOW);
  delayMicroseconds(b ? 6 : 60);
  pinMode(OW, INPUT); delayMicroseconds(b ? 64 : 10);
  interrupts();
}

bool owRead() {
  noInterrupts();
  pinMode(OW, OUTPUT); digitalWrite(OW, LOW); delayMicroseconds(6);
  pinMode(OW, INPUT); delayMicroseconds(9);
  bool b = digitalRead(OW);
  interrupts();
  delayMicroseconds(55);
  return b;
}

void owByte(uint8_t v) {
  for (int i = 0; i < 8; i++) owBit((v >> i) & 1);
}

uint8_t owIn() {
  uint8_t v = 0;
  for (int i = 0; i < 8; i++) if (owRead()) v |= 1 << i;
  return v;
}

void dsTest() {
  if (!owReset()) {
    Serial.println("DS18B20 সাড়া দেয়নি: হলুদ তার, পুল-আপ দেখো");
    return;
  }
  owByte(0xCC); owByte(0x44); delay(800);         // মাপো
  owReset(); owByte(0xCC); owByte(0xBE);          // পড়ো
  int16_t raw = owIn() | (owIn() << 8);
  Serial.printf("DS18B20 আছে। পানির তাপ: %.1f °C\n", raw / 16.0);
}

// ---- OLED: খোঁজা, তারপর পর্দায় ডোরাকাটা দাগ ----
void oledCmd(uint8_t c) {
  Wire.beginTransmission(0x3C);
  Wire.write(0x00); Wire.write(c);
  Wire.endTransmission();
}

void oledTest() {
  Wire.begin(21, 22);
  int found = 0;
  for (int a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("I2C-তে পাওয়া গেছে 0x%02X\n", a);
      found = a;
    }
  }
  if (found != 0x3C) {
    Serial.println("0x3C নেই: SDA-21, SCL-22, VCC-3V3 দেখো");
    return;
  }
  const uint8_t init[] = {0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00,
                          0x40, 0x8D, 0x14, 0x20, 0x00, 0xA1, 0xC8,
                          0xDA, 0x12, 0x81, 0xCF, 0xD9, 0xF1, 0xDB,
                          0x40, 0xA4, 0xA6, 0xAF};
  for (uint8_t c : init) oledCmd(c);
  oledCmd(0x21); oledCmd(0); oledCmd(127);        // পুরো পর্দা
  oledCmd(0x22); oledCmd(0); oledCmd(7);
  for (int i = 0; i < 1024; i += 16) {
    Wire.beginTransmission(0x3C);
    Wire.write(0x40);
    for (int j = 0; j < 16; j++) Wire.write((i + j) & 8 ? 0xFF : 0x00);
    Wire.endTransmission();
  }
  Serial.println("OLED ঠিক: পর্দায় খাড়া ডোরাকাটা দাগ");
}

// ---- SIM800L: Serial আর মডিউলের মাঝে সেতু, "exit" দিলে শেষ ----
void gsmBridge() {
  gsm.begin(9600, SERIAL_8N1, GSM_RX, GSM_TX);
  Serial.println("সেতু চালু। AT লেখো; বের হতে exit");
  gsm.println("AT");
  String line;
  while (true) {
    while (gsm.available()) Serial.write(gsm.read());
    while (Serial.available()) {
      char c = Serial.read();
      if (c == '\n') {
        if (line == "exit") { gsm.end(); return; }
        gsm.println(line); line = "";
      } else if (c != '\r') line += c;
    }
  }
}

void help() {
  Serial.println("\nআদেশ: info led btn buzz ldr pir ir rain soil");
  Serial.println("      dht hc servo oled relay ds ph turb tds gsm");
  Serial.println("      a <পিন> (যেকোনো অ্যানালগ) · d <পিন> (ডিজিটাল)");
}

void setup() {
  Serial.begin(115200);
  for (int p : {LED_R, LED_G, LED_Y, BUZZER, RELAY}) {
    pinMode(p, OUTPUT); digitalWrite(p, LOW);
  }
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(SENS_PWR, OUTPUT); digitalWrite(SENS_PWR, LOW);
  delay(500);
  Serial.println("\nWiringCheck চালু।");
  help();
}

void run(String c) {
  if (c == "info") {
    Serial.printf("ESP32 ঠিক আছে। চিপ %s, %d MHz\n",
                  ESP.getChipModel(), (int)ESP.getCpuFreqMHz());
  } else if (c == "led") {
    for (int p : {LED_R, LED_G, LED_Y}) {
      Serial.printf("GPIO %d জ্বলছে\n", p);
      digitalWrite(p, HIGH); delay(1000); digitalWrite(p, LOW);
    }
  } else if (c == "btn") {
    Serial.println("১০ সেকেন্ড: বোতাম চাপো আর ছাড়ো");
    unsigned long t0 = millis();
    int last = -1;
    while (millis() - t0 < 10000) {
      int now = digitalRead(BUTTON);
      if (now != last) Serial.println(now ? "ছাড়া" : "চাপা");
      last = now; delay(20);
    }
  } else if (c == "buzz") {
    beep(3);
  } else if (c == "ldr") {
    watch("LDR", LDR, true);
  } else if (c == "pir") {
    Serial.println("চালুর পর প্রথম ১ মিনিট PIR নিজেকে গোছায়");
    watch("PIR", PIR, false);
  } else if (c == "ir") {
    watch("IR (LOW = বাধা)", IR, false);
  } else if (c == "rain" || c == "soil" || c == "tds") {
    int pin = c == "rain" ? RAIN : c == "soil" ? SOIL : TDS;
    digitalWrite(SENS_PWR, HIGH); delay(100);     // GPIO 14 দিয়ে বিদ্যুৎ
    watch(c.c_str(), pin, true);
    digitalWrite(SENS_PWR, LOW);
  } else if (c == "ph" || c == "turb") {
    watch(c.c_str(), c == "ph" ? PH : TURB, true);
  } else if (c == "dht") {
    for (int i = 0; i < 5; i++) {
      int t, h;
      if (dhtRead(t, h)) Serial.printf("DHT11: %d °C, %d%%\n", t, h);
      else Serial.println("DHT11 পড়া যায়নি: DATA-4, VCC-3V3 দেখো");
      delay(2000);
    }
  } else if (c == "hc") {
    pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
    for (int i = 0; i < 10; i++) {
      float d = distCm();
      if (d < 0) Serial.println("HC-SR04: -- (সাড়া নেই)");
      else Serial.printf("HC-SR04: %.1f সেমি\n", d);
      delay(500);
    }
  } else if (c == "servo") {
    ledcAttach(SERVO, 50, 14);
    for (int d : {10, 100, 10}) {
      Serial.printf("সার্ভো %d°\n", d);
      servoTo(d); delay(1000);
    }
    ledcDetach(SERVO);
  } else if (c == "relay") {
    for (int i = 0; i < 3; i++) {
      digitalWrite(RELAY, HIGH); delay(500);
      digitalWrite(RELAY, LOW); delay(500);
    }
    Serial.println("রিলে: তিনবার খট-খট শোনা উচিত");
  } else if (c == "ds") {
    dsTest();
  } else if (c == "oled") {
    oledTest();
  } else if (c == "gsm") {
    gsmBridge();
  } else if (c.startsWith("a ") || c.startsWith("d ")) {
    int pin = c.substring(2).toInt();
    watch("পিন", pin, c[0] == 'a');
  } else {
    help();
  }
  Serial.println("-- শেষ --");
}

void loop() {
  if (Serial.available()) {
    String c = Serial.readStringUntil('\n');
    c.trim(); c.toLowerCase();
    if (c.length()) run(c);
  }
}
