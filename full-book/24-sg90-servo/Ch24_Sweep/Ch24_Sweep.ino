// অধ্যায় ২৪ – SG90 সার্ভো: ধীরে ধীরে এপাশ-ওপাশ ঘোরা
// সংযোগ: কমলা (সংকেত) → GPIO 13, লাল → VIN (৫ V), বাদামি → GND
//        লাইব্রেরি: ESP32Servo · Serial Monitor: 115200 baud
#include <ESP32Servo.h>

const int SERVO_PIN = 13;           // মাস্টার পিন-ম্যাপ
const int MIN_US = 500;             // ০°-এর পালস (মাইক্রোসেকেন্ড)
const int MAX_US = 2400;            // ১৮০°-এর পালস
const int LOW_DEG = 10;             // শুরুতে দুই প্রান্ত থেকে ১০° দূরে থাকি,
const int HIGH_DEG = 170;           // যাতে ভেতরের থামানোর খাঁজে ধাক্কা না লাগে

Servo arm;

void setup() {
  Serial.begin(115200);
  arm.setPeriodHertz(50);           // প্রতি ২০ ms-এ একটি পালস
  arm.attach(SERVO_PIN, MIN_US, MAX_US);
  arm.write(90);                    // মাঝখানে
  Serial.println("মাঝখানে: ৯০°");
  delay(1000);
}

void loop() {
  for (int a = LOW_DEG; a <= HIGH_DEG; a++) {   // ১° করে বাড়াও
    arm.write(a);
    delay(15);                      // প্রতি ধাপে ১৫ ms: মসৃণ ঘোরা
  }
  Serial.printf("পৌঁছেছে: %d°\n", HIGH_DEG);
  delay(500);
  for (int a = HIGH_DEG; a >= LOW_DEG; a--) {   // ফিরে আসো
    arm.write(a);
    delay(15);
  }
  Serial.printf("পৌঁছেছে: %d°\n", LOW_DEG);
  delay(500);
}
