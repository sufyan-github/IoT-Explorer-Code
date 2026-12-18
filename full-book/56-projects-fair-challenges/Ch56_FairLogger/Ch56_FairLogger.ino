// অধ্যায় ৫৬ – বিজ্ঞান মেলার তথ্য-খাতা: নির্দিষ্ট ফাঁকে CSV, পরীক্ষার নম্বর, দাগ
// সংযোগ: DHT11 → 4 · LDR AO → 34 · মাটির সেন্সর AO → 32, VCC → 14 · বোতাম 17 ↔ GND
// Serial 115200: t2 = পরীক্ষা ২ · i30 = প্রতি ৩০ s · p = থামাও/চালাও · h = শিরোনাম
#include <DHT.h>
DHT dht(4, DHT11);
const int LDR = 34, SOIL = 32, SOIL_PWR = 14, BUTTON = 17;
int trial = 1;
unsigned long intervalMs = 10000, startMs = 0, lastLog = 0;
bool running = true;
int marks = 0;                               // কতবার বোতামে দাগ

int readSoil() {
  digitalWrite(SOIL_PWR, HIGH); delay(20);
  int v = analogRead(SOIL);
  digitalWrite(SOIL_PWR, LOW);
  return v;
}

void header() {
  Serial.println("trial,seconds,temp_C,hum_pct,light_raw,soil_raw,marks");
}

void logRow() {
  Serial.printf("%d,%lu,%.1f,%.0f,%d,%d,%d\n", trial, (millis() - startMs) / 1000,
                dht.readTemperature(), dht.readHumidity(),
                analogRead(LDR), readSoil(), marks);
}

void commands() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == 't') {                            // নতুন পরীক্ষা: সময় আর দাগ শূন্য থেকে
    trial = max(1, (int)Serial.parseInt()); startMs = millis(); marks = 0;
  }
  else if (c == 'i') intervalMs = constrain(Serial.parseInt(), 2, 3600) * 1000UL;
  else if (c == 'p') running = !running;
  else if (c == 'h') header();
  while (Serial.available()) Serial.read();
  Serial.printf("# পরীক্ষা %d · প্রতি %lu s · %s\n", trial, intervalMs / 1000,
                running ? "চলছে" : "থামানো");
}

void setup() {
  Serial.begin(115200);
  pinMode(SOIL_PWR, OUTPUT); digitalWrite(SOIL_PWR, LOW);
  pinMode(BUTTON, INPUT_PULLUP);
  dht.begin();
  startMs = millis();
  header();
}

void loop() {
  commands();
  static bool last = false;
  bool down = digitalRead(BUTTON) == LOW;
  if (down && !last) {                       // ঘটনা: "এখন ঢাকনা খুললাম", "পানি দিলাম"
    marks++;
    Serial.printf("# দাগ %d · %lu s\n", marks, (millis() - startMs) / 1000);
  }
  last = down;
  if (running && millis() - lastLog >= intervalMs) { lastLog = millis(); logRow(); }
  delay(20);
}
