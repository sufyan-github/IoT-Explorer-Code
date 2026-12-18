int a[5];
void loop() {
  for (int i = 0; i <= 5; i++) a[i] = analogRead(34);
  long sum = 0;
  for (int i = 0; i <= 5; i++) sum += a[i];
  Serial.println(sum / 5);
}
