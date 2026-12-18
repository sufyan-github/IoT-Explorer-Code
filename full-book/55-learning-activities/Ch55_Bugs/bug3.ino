void loop() {
  if (digitalRead(17) == LOW) Serial.println("চাপ!");
  digitalWrite(25, HIGH); delay(5000);  // ৫ s লাল
  digitalWrite(25, LOW);  delay(5000);
}
