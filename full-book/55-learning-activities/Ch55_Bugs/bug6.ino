unsigned long last = 0;
void loop() {
  if (millis() > last + 1000) {        // প্রতি সেকেন্ডে
    last = millis();
    Serial.println("টিক");
  }
}
