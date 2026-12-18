// অধ্যায় ৩২ – লুপ আর অ্যারে: নামতা, তারার ত্রিভুজ, LED-দৌড়, আর মাপের গড়-সর্বোচ্চ
// সংযোগ: লাল LED 25, সবুজ 26, হলুদ 27 (প্রতিটি ২২০ Ω) · LDR AO → GPIO 34 · Serial: 115200
const int LED_PINS[] = {25, 26, 27};           // অ্যারে: তিনটি পিন এক নামে
const int N_LEDS = sizeof(LED_PINS) / sizeof(LED_PINS[0]);   // = 3
const int LDR_PIN = 34;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n৭-এর নামতা (for লুপ):");
  for (int i = 1; i <= 10; i++) {
    Serial.printf("7 x %2d = %2d\n", i, 7 * i);
  }

  Serial.println("\nতারার ত্রিভুজ (লুপের ভেতরে লুপ):");
  for (int row = 1; row <= 5; row++) {
    for (int star = 1; star <= row; star++) Serial.print("* ");
    Serial.println();
  }

  for (int i = 0; i < N_LEDS; i++) pinMode(LED_PINS[i], OUTPUT);
}

void loop() {
  for (int i = 0; i < N_LEDS; i++) {          // সামনে দৌড়
    digitalWrite(LED_PINS[i], HIGH); delay(150); digitalWrite(LED_PINS[i], LOW);
  }
  for (int i = N_LEDS - 1; i >= 0; i--) {     // পেছনে দৌড়
    digitalWrite(LED_PINS[i], HIGH); delay(150); digitalWrite(LED_PINS[i], LOW);
  }

  int samples[5];                             // ৫টি মাপ রাখার অ্যারে
  int k = 0;
  while (k < 5) {                             // while লুপ: ৫টি না হওয়া পর্যন্ত
    samples[k] = analogRead(LDR_PIN);
    k++;
    delay(20);
  }
  long sum = 0;
  int biggest = samples[0];
  for (int i = 0; i < 5; i++) {
    sum += samples[i];
    if (samples[i] > biggest) biggest = samples[i];
  }
  Serial.printf("৫টি মাপ: %d %d %d %d %d · গড় %ld · সর্বোচ্চ %d\n", samples[0],
                samples[1], samples[2], samples[3], samples[4], sum / 5, biggest);
}
