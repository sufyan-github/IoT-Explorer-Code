// অধ্যায় ৫৫ · পরীক্ষণ ৫–৬ – DHT11 আর মাটির সেন্সর, প্রতি ২ s এক সারি CSV
// সংযোগ: DHT11 → 4 · মাটির সেন্সর AO → 32, VCC → GPIO 14 (শুধু মাপার সময় চালু)
#include <DHT.h>
DHT dht(4, DHT11);
const int SOIL = 32, SOIL_PWR = 14;

int readSoil() {
  digitalWrite(SOIL_PWR, HIGH); delay(20);   // অল্প সময় চালু: ক্ষয় কম
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogRead(SOIL);
  digitalWrite(SOIL_PWR, LOW);
  return s / 16;
}

void setup() {
  Serial.begin(115200);
  pinMode(SOIL_PWR, OUTPUT); digitalWrite(SOIL_PWR, LOW);
  dht.begin();
  Serial.println("seconds,temp_C,hum_pct,soil_raw");
}

void loop() {
  Serial.printf("%lu,%.1f,%.0f,%d\n", millis() / 1000,
                dht.readTemperature(), dht.readHumidity(), readSoil());
  delay(2000);
}
