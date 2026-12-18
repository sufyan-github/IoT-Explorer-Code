// প্রকল্প P20 (ছোট বই, অধ্যায় ১৪) – ধাপ ১: SIM800L পরীক্ষা
// Serial Monitor-এ যা লেখো তা মডিউলে যায়, মডিউলের উত্তর Serial-এ আসে।
// সংযোগ: SIM800L TXD → GPIO 32 · RXD ← ১ kΩ ← GPIO 33
//        VCC ← ৩টি AA (৩.৬–৪.২ V) · সব GND এক
// Serial Monitor: 115200, "Both NL & CR"
HardwareSerial gsm(2);                 // ESP32-এর দ্বিতীয় UART
const int GSM_RX = 32, GSM_TX = 33;

void setup() {
  Serial.begin(115200);
  gsm.begin(9600, SERIAL_8N1, GSM_RX, GSM_TX);
  delay(3000);                         // মডিউল চালু হতে সময় দাও
  Serial.println("চেষ্টা করো: AT · AT+CSQ · AT+CREG? · AT+CCID · AT+COPS?");
  gsm.println("AT");
}

void loop() {
  while (Serial.available()) gsm.write(Serial.read());   // কম্পিউটার → মডিউল
  while (gsm.available()) Serial.write(gsm.read());      // মডিউল → কম্পিউটার
}
