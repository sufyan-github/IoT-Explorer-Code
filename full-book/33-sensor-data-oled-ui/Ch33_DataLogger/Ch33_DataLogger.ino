// অধ্যায় ৩৩ – তিন সেন্সর, তিন ছন্দে পড়া, CSV-তে লেখা, আর Serial থেকে আদেশ নেওয়া
// সংযোগ: DHT11 DATA → GPIO 4 · LDR AO → GPIO 34 · মাটির সেন্সর VCC → GPIO 14, AO → GPIO 32
//        সব মডিউলের VCC 3V3 (মাটি বাদে), GND একসঙ্গে · Serial: 115200, "Newline"
#include <DHT.h>
const int DHT_PIN = 4, LDR_PIN = 34, SOIL_PIN = 32, SOIL_PWR = 14;
DHT dht(DHT_PIN, DHT11);

float tempC = NAN, hum = NAN, light = 0, soil = NAN;  // শেষ ভালো মান
int dhtErrors = 0;
unsigned long tDht = 0, tLdr = 0, tSoil = 0, tLog = 0;
unsigned long logMs = 2000;                           // কত পরপর এক সারি লিখব
char format = 'c';                                    // c CSV · p Plotter · t মানুষ

bool due(unsigned long &last, unsigned long period) {  // অধ্যায় ৩২-এর timeFor()
  if (millis() - last >= period) { last = millis(); return true; }
  return false;
}

void readDht() {                                      // DHT11: ২ সেকেন্ডে একবারের বেশি নয়
  float t = dht.readTemperature(), h = dht.readHumidity();
  if (isnan(t + h) || t < 0 || t > 50 || h < 5 || h > 95) { dhtErrors++; return; }
  tempC = t; hum = h;                                 // শুধু বিশ্বাসযোগ্য মান রাখি
}

void readLdr() {                                      // দ্রুত পড়া + EMA (অধ্যায় ৩০)
  float pct = 100.0 - analogRead(LDR_PIN) * 100.0 / 4095;
  light = 0.2 * pct + 0.8 * light;
}

void readSoil() {                                     // শুধু মাপার সময় বিদ্যুৎ (অধ্যায় ১৭)
  digitalWrite(SOIL_PWR, HIGH); delay(50);
  int raw = analogRead(SOIL_PIN);
  digitalWrite(SOIL_PWR, LOW);
  soil = constrain((raw - 3900) * 100.0 / (1500 - 3900), 0, 100);
}
void printHeader() {
  if (format == 'c')
    Serial.println("time_s,temp_C,hum_pct,light_pct,soil_pct,dht_errors"); }
void logRow() {
  float s = millis() / 1000.0;
  if (format == 'c') Serial.printf("%.1f,%.1f,%.0f,%.0f,%.0f,%d\n",
                                  s, tempC, hum, light, soil, dhtErrors);
  else if (format == 'p') Serial.printf("temp:%.1f,hum:%.0f,light:%.0f,soil:%.0f\n",
                                       tempC, hum, light, soil);
  else Serial.printf("[%6.1f s] তাপ %.1f °C · আর্দ্রতা %.0f%% · আলো %.0f%% · "
                     "মাটি %.0f%% · DHT-ত্রুটি %d\n",
                     s, tempC, hum, light, soil, dhtErrors);
}

void handleCommand(String cmd) {                      // Serial থেকে আসা এক লাইন
  cmd.trim(); cmd.toLowerCase();
  if (cmd == "help") Serial.println("help · status · rate <ms> · csv · plot · text");
  else if (cmd == "status") Serial.printf("rate %lu ms · format %c · DHT-ত্রুটি %d\n",
                                          logMs, format, dhtErrors);
  else if (cmd.startsWith("rate ")) {
    long v = cmd.substring(5).toInt();
    if (v >= 500 && v <= 60000) { logMs = v; Serial.printf("এখন প্রতি %lu ms\n", logMs); }
    else Serial.println("৫০০ থেকে ৬০০০০-এর মধ্যে দাও");
  }
  else if (cmd == "csv" || cmd == "plot" || cmd == "text") {
    format = cmd[0]; printHeader(); }
  else Serial.printf("চিনি না: \"%s\" (help লেখো)\n", cmd.c_str());
}

void setup() {
  Serial.begin(115200);
  pinMode(SOIL_PWR, OUTPUT);
  digitalWrite(SOIL_PWR, LOW);
  dht.begin();
  delay(1000);
  printHeader();
}

void loop() {
  if (Serial.available()) handleCommand(Serial.readStringUntil('\n'));
  if (due(tLdr, 200))   readLdr();
  if (due(tDht, 2000))  readDht();
  if (due(tSoil, 10000)) readSoil();
  if (due(tLog, logMs)) logRow();
}
