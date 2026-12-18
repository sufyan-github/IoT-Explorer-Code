int presses = 0;
void loop() {
  if (digitalRead(17) == LOW) presses++;
  if (presses = 5) {                   // ৫ চাপ হলে বিপ
    digitalWrite(16, HIGH); delay(100); digitalWrite(16, LOW);
  }
}
