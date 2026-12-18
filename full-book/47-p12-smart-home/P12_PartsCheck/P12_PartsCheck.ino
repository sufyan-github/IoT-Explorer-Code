// প্রকল্প P12 (অধ্যায় ৪৭) – অংশ-পরীক্ষা: প্রতিটি যন্ত্র আলাদা করে
// সংযোগ: PIR 39 · DHT11 4 · রিলে IN 23 (DC+ → VIN) · সার্ভো 13 (VIN) · LED 25/26/27
//        বাজার 16 · Serial 115200: l বাতি · f পাখা (রিলে) · d দরজা · b বাজার
#include <DHT.h>
#include <ESP32Servo.h>

const int PIR_PIN = 39, RELAY_PIN = 23, SERVO_PIN = 13, BUZZER_PIN = 16;
const int LED_ALERT = 25, LED_HOME = 26, LED_LIGHT = 27;
DHT dht(4, DHT11);
Servo door;
bool lightOn = false, fanOn = false, doorOpen = false;

void setup() {
  Serial.begin(115200);
  int outs[] = {RELAY_PIN, BUZZER_PIN, LED_ALERT, LED_HOME, LED_LIGHT};
  for (int p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(PIR_PIN, INPUT);
  dht.begin();
  door.setPeriodHertz(50);
  door.attach(SERVO_PIN, 500, 2400);
  door.write(0);
  Serial.println("l বাতি · f পাখা · d দরজা · b বাজার · PIR-কে ১ মিনিট স্থির হতে দাও");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'l') { lightOn = !lightOn; digitalWrite(LED_LIGHT, lightOn); }
    if (c == 'f') { fanOn = !fanOn; digitalWrite(RELAY_PIN, fanOn); }   // ক্লিক শোনো
    if (c == 'd') { doorOpen = !doorOpen; door.write(doorOpen ? 90 : 0); }
    if (c == 'b') {
      digitalWrite(BUZZER_PIN, HIGH); delay(200); digitalWrite(BUZZER_PIN, LOW);
    }
  }
  static unsigned long t = 0;
  if (millis() - t >= 2000) {
    t = millis();
    bool m = digitalRead(PIR_PIN);
    digitalWrite(LED_ALERT, m);                 // নড়াচড়া দেখলে লাল
    Serial.printf("PIR %s · %.0f °C %.0f%% · বাতি %d পাখা %d দরজা %d\n",
                  m ? "নড়াচড়া" : "-", dht.readTemperature(), dht.readHumidity(),
                  lightOn, fanOn, doorOpen);
  }
}
