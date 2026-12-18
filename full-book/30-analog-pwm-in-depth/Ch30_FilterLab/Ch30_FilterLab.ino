// অধ্যায় ৩০ – একই সংকেত, চার রকম পাঠ: কাঁচা, গড়, মধ্যমা, EMA (Serial Plotter-এ দেখো)
// সংযোগ: LDR মডিউল VCC → 3V3 · GND → GND · AO → GPIO 34 · Serial: 115200
const int SENSOR_PIN = 34;
const bool ADD_SPIKES = true;        // পরীক্ষার জন্য মাঝে মাঝে নকল "স্পাইক" যোগ
const int N_MEAN = 8, N_MED = 5;
const float ALPHA = 0.1;             // EMA: ছোট = বেশি মসৃণ, কিন্তু ধীর

int bufMean[N_MEAN], bufMed[N_MED];
int iMean = 0, iMed = 0;
float ema = -1;

int median5(const int *a) {          // ৫টি মান সাজিয়ে মাঝেরটি
  int b[N_MED];
  for (int i = 0; i < N_MED; i++) b[i] = a[i];
  for (int i = 1; i < N_MED; i++)    // ছোট্ট "insertion sort"
    for (int j = i; j > 0 && b[j - 1] > b[j]; j--) std::swap(b[j], b[j - 1]);
  return b[N_MED / 2];
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);                     // ০–৪০৯৫ (ডিফল্টও এটিই)
  analogSetPinAttenuation(SENSOR_PIN, ADC_11db); // প্রায় ০.১৫–৩.১ V (ডিফল্টও এটিই)
  int first = analogRead(SENSOR_PIN);
  for (int i = 0; i < N_MEAN; i++) bufMean[i] = first;
  for (int i = 0; i < N_MED; i++) bufMed[i] = first;
}

void loop() {
  int raw = analogRead(SENSOR_PIN);
  if (ADD_SPIKES && random(40) == 0) raw = (raw > 2000) ? 0 : 4095;   // নকল ভুল পাঠ

  bufMean[iMean] = raw; iMean = (iMean + 1) % N_MEAN;   // চলমান গড়
  long sum = 0;
  for (int i = 0; i < N_MEAN; i++) sum += bufMean[i];
  int mean = sum / N_MEAN;

  bufMed[iMed] = raw; iMed = (iMed + 1) % N_MED;         // চলমান মধ্যমা
  int med = median5(bufMed);

  if (ema < 0) ema = raw;                                 // EMA
  ema = ALPHA * raw + (1 - ALPHA) * ema;

  Serial.printf("raw:%d,mean:%d,median:%d,ema:%d\n", raw, mean, med, (int)ema);
  delay(20);                                              // সেকেন্ডে ৫০টি পাঠ
}
