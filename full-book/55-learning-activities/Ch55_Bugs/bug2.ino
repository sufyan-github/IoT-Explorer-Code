const int LED = 26;
void setup() {
  Serial.begin(115200);                // pinMode কোথায়?
}
void loop() {
  digitalWrite(LED, HIGH); delay(500);
  digitalWrite(LED, LOW);  delay(500);
}
