// অধ্যায় ৫৫ · অনুশীলন I5 – থার্মোস্ট্যাট: ৩০ °C-এ রিলে চালু, ২৮ °C-এ বন্ধ
// সংযোগ: DHT11 → 4 · রিলে IN → 23 (কিটের রিলে HIGH = চালু; শুধু ৫ V লোড) · লাল LED 25
#include <DHT.h>
DHT dht(4, DHT11);
const int RELAY = 23, LED = 25;
const float ON_C = 30, OFF_C = 28;
bool fanOn = false;

void setup() {
  Serial.begin(115200);
  pinMode(RELAY, OUTPUT); pinMode(LED, OUTPUT);
  dht.begin();
}

void loop() {
  float t = dht.readTemperature();
  if (isnan(t)) { Serial.println("DHT11 সাড়া দেয়নি"); delay(2000); return; }
  if (!fanOn && t >= ON_C) fanOn = true;
  if (fanOn && t <= OFF_C) fanOn = false;   // মাঝে আগের অবস্থাই থাকে
  digitalWrite(RELAY, fanOn); digitalWrite(LED, fanOn);
  Serial.printf("%.1f °C · পাখা %s\n", t, fanOn ? "চালু" : "বন্ধ");
  delay(2000);                              // DHT11: ১ s-এর কম ফাঁকে নয়
}
