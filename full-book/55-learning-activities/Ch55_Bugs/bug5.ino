void setup() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
}
void loop() {
  Serial.println(analogRead(25));      // মাটির সেন্সর 25-এ
  delay(1000);
}
