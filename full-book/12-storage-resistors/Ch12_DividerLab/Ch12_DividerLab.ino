// অধ্যায় ১২ – রেজিস্টর ল্যাব: ভোল্টেজ বিভাজক মেপে অজানা রেজিস্টর বের করা
// সংযোগ: 3V3 → R_TOP → মাঝের বিন্দু → R_BOTTOM → GND; মাঝের বিন্দু → GPIO 34
// বোর্ড: "ESP32 Dev Module" · Serial Monitor: 115200 baud
const int   ADC_PIN  = 34;        // ADC1, শুধু ইনপুট (অধ্যায় ৮)
const float R_TOP    = 10000.0;   // ওপরের রেজিস্টর: জানা মান (১০ kΩ)
const float R_BOTTOM = 10000.0;   // নিচের রেজিস্টর: গায়ের রং দেখে যা লেখা
const float VCC_MV   = 3300.0;    // 3V3 রেল; মাল্টিমিটারে মেপে বসালে ফল আরও নির্ভুল

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("বিভাজক মাপা শুরু…");
}

void loop() {
  long sum = 0;
  for (int i = 0; i < 16; i++) {           // ১৬ বার পড়ে গড়: শব্দ (নয়েজ) কমে
    sum += analogReadMilliVolts(ADC_PIN);
    delay(5);
  }
  float vMid = sum / 16.0;                  // মাঝের বিন্দুর ভোল্টেজ (mV)
  float expected = VCC_MV * R_BOTTOM / (R_TOP + R_BOTTOM);
  float rBottom = R_TOP * vMid / (VCC_MV - vMid);   // মাপ থেকে নিচের রেজিস্টর
  float errPct = (rBottom - R_BOTTOM) * 100.0 / R_BOTTOM;
  Serial.printf("মাপা: %.0f mV · প্রত্যাশিত: %.0f mV · নিচের R ≈ %.0f Ω (%+.1f%%)\n",
                vMid, expected, rBottom, errPct);
  delay(1000);
}
