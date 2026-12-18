// অধ্যায় ১৯ – পার্কিং সহায়ক: পাঁচ মাপের মধ্যমা + তিন রঙের বাতি
// সংযোগ: HC-SR04 আগের মতো (TRIG 18, ECHO বিভাজক দিয়ে 19, VCC → VIN)
//        লাল LED GPIO 25, সবুজ GPIO 26, হলুদ GPIO 27 (প্রতিটি ২২০ Ω দিয়ে)
const int TRIG_PIN = 18, ECHO_PIN = 19;
const int RED_PIN = 25, GREEN_PIN = 26, YELLOW_PIN = 27;

float readOnce() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
  return (us == 0) ? 999 : us * 0.0343 / 2.0;     // না পেলে "অনেক দূরে" ধরি
}

float readMedian() {             // পাঁচবার মেপে মাঝের মানটি: হঠাৎ ভুল মান বাদ পড়ে
  float v[5];
  for (int i = 0; i < 5; i++) { v[i] = readOnce(); delay(60); }
  for (int i = 0; i < 4; i++)              // ছোট থেকে বড় সাজানো (বাবল সর্ট)
    for (int j = 0; j < 4 - i; j++)
      if (v[j] > v[j + 1]) { float t = v[j]; v[j] = v[j + 1]; v[j + 1] = t; }
  return v[2];
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  pinMode(RED_PIN, OUTPUT); pinMode(GREEN_PIN, OUTPUT); pinMode(YELLOW_PIN, OUTPUT);
}

void loop() {
  float d = readMedian();
  digitalWrite(GREEN_PIN,  d > 50);              // ৫০ সেমির বেশি: নিরাপদ
  digitalWrite(YELLOW_PIN, d > 20 && d <= 50);   // ২০–৫০ সেমি: সাবধান
  digitalWrite(RED_PIN,    d <= 20);             // ২০ সেমির কম: থামো
  if (d >= 999) Serial.println("সামনে কিছু নেই (৫ মিটারের মধ্যে)");
  else          Serial.printf("দূরত্ব (মধ্যমা): %.1f সেমি\n", d);
}
