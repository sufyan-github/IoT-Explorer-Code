// অধ্যায় ১০ – জাম্পার তার পরীক্ষক: ভালো, ভাঙা নাকি ঢিলে?
// সংযোগ: পরীক্ষার তারের এক মাথা GPIO 17-এর সারিতে, অন্য মাথা GND রেলে
//        অন-বোর্ড LED (GPIO 2) · Serial Monitor: 115200 baud
// পরীক্ষার সময় তারটি আলতো করে নাড়াও; ঢিলে সংযোগ ধরা পড়বে
const int TEST_PIN = 17;            // ভেতরের পুল-আপ আছে
const int LED_PIN  = 2;
const unsigned long WINDOW_MS = 5000;   // প্রতি ৫ সেকেন্ডে একটি রায়

unsigned long windowStart = 0;
unsigned long samples = 0, openSamples = 0;
int breaks = 0;                     // সংযোগ কতবার ছিন্ন হলো
bool wasConnected = true;

void setup() {
  Serial.begin(115200);
  pinMode(TEST_PIN, INPUT_PULLUP);  // তার ঠিক থাকলে পিন LOW (GND-এ যুক্ত)
  pinMode(LED_PIN, OUTPUT);
  Serial.println("তার লাগিয়ে আলতো করে নাড়াও…");
  windowStart = millis();
}

void loop() {
  bool connected = (digitalRead(TEST_PIN) == LOW);
  digitalWrite(LED_PIN, connected ? HIGH : LOW);
  samples++;
  if (!connected) openSamples++;
  if (wasConnected && !connected) breaks++;   // যুক্ত থেকে বিচ্ছিন্ন হলো
  wasConnected = connected;

  if (millis() - windowStart >= WINDOW_MS) {  // ৫ সেকেন্ড শেষ: রায় দাও
    if (openSamples == 0) {
      Serial.println("ভালো তার: পুরো সময় যুক্ত ছিল");
    } else if (openSamples == samples) {
      Serial.println("ভাঙা তার বা ঠিকমতো লাগানো নয়: কোনো সংযোগ নেই");
    } else {
      Serial.printf("ঢিলে তার: %d বার সংযোগ ছিন্ন হয়েছে\n", breaks);
    }
    samples = 0; openSamples = 0; breaks = 0;
    windowStart = millis();
  }
  delay(1);
}
