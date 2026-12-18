// অধ্যায় ৫৫ · অনুশীলন I6 – সিরিয়ালের আদেশ: led on · led off · blink 5 · temp?
// সংযোগ: সবুজ LED 26 · DHT11 → 4 · Serial Monitor-এ লাইনের শেষে "Newline"
#include <DHT.h>
DHT dht(4, DHT11);
const int LED = 26;

void setup() { Serial.begin(115200); pinMode(LED, OUTPUT); dht.begin(); }

void loop() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim(); cmd.toLowerCase();
  if (cmd == "led on") digitalWrite(LED, HIGH);
  else if (cmd == "led off") digitalWrite(LED, LOW);
  else if (cmd.startsWith("blink ")) {
    int n = constrain(cmd.substring(6).toInt(), 1, 20);
    for (int i = 0; i < n; i++) {
      digitalWrite(LED, HIGH); delay(200); digitalWrite(LED, LOW); delay(200);
    }
  } else if (cmd == "temp?") Serial.printf("%.1f °C\n", dht.readTemperature());
  else { Serial.printf("বুঝিনি: \"%s\"\n", cmd.c_str()); return; }
  Serial.println("ঠিক আছে");
}
