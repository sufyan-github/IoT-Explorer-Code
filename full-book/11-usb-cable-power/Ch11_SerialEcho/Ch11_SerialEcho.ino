// অধ্যায় ১১ – USB কেবলে দুই দিকের কথা: Serial প্রতিধ্বনি
// কোনো তার লাগবে না · বোর্ড: "ESP32 Dev Module" · Serial Monitor: 115200 baud
// Serial Monitor-এ কিছু লিখে Enter চাপো; বোর্ড তা বড় হাতের অক্ষরে ফেরত পাঠাবে
const int LED_PIN = 2;      // প্রতিটি বার্তা পেলে অন-বোর্ড LED একবার জ্বলবে

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  delay(1000);
  Serial.println("USB সংযোগ ঠিক আছে! ইংরেজিতে কিছু লিখে Enter চাপো।");
}

void loop() {
  if (Serial.available() > 0) {                 // কম্পিউটার থেকে কিছু এসেছে?
    String msg = Serial.readStringUntil('\n');  // এক লাইন পড়ো
    msg.trim();                                 // শেষের ফাঁকা অংশ বাদ
    digitalWrite(LED_PIN, HIGH);
    String reply = msg;
    reply.toUpperCase();                        // বড় হাতের অক্ষর বানাও
    Serial.print("তুমি লিখেছ: ");
    Serial.println(msg);
    Serial.print("ESP32 বলছে: ");
    Serial.println(reply);
    Serial.printf("অক্ষর সংখ্যা: %d · চালুর পর %lu ms\n", msg.length(), millis());
    delay(100);
    digitalWrite(LED_PIN, LOW);
  }
}
