// অধ্যায় ২৪ – নিজের সার্ভো মাপো: Serial Monitor-এ পালসের দৈর্ঘ্য লিখে পাঠাও
// সংযোগ: কমলা → GPIO 13, লাল → VIN, বাদামি → GND
//        Serial Monitor: 115200 baud, লাইনের শেষে "Newline"
#include <ESP32Servo.h>

const int SERVO_PIN = 13;
Servo arm;
int us = 1500;                      // শুরু মাঝখান থেকে

void setup() {
  Serial.begin(115200);
  arm.setPeriodHertz(50);
  arm.attach(SERVO_PIN, 500, 2500); // লাইব্রেরির পুরো সীমা
  arm.writeMicroseconds(us);
  Serial.println("৫০০ থেকে ২৫০০-এর মধ্যে একটি সংখ্যা লিখে Enter চাপো।");
  Serial.println("প্রান্তে গুনগুন শব্দ হলে সঙ্গে সঙ্গে ২০–৫০ কমাও/বাড়াও।");
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    int v = line.toInt();           // লেখা থেকে সংখ্যা (না পারলে 0)
    if (v >= 500 && v <= 2500) {
      us = v;
      arm.writeMicroseconds(us);
      Serial.printf("পালস = %d µs\n", us);
    } else {
      Serial.println("৫০০–২৫০০-এর মধ্যে লেখো।");
    }
  }
}
