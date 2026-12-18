void loop() {
  int raw = analogRead(34);
  float pct = raw / 4095 * 100;        // শতাংশ
  Serial.println(pct);                 // সবসময় 0.00, কখনো 100.00
  delay(500);
}
