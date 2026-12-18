// অধ্যায় ৫৫ · অনুশীলন I3 – গড় বনাম মধ্যমা: একটি লাফানো মান কী করে
// সংযোগ: LDR AO → 34 · মাপার মাঝে একবার টর্চ জ্বালিয়ে নিভিয়ে দেখো
const int LDR = 34, N = 15;

void setup() { Serial.begin(115200); }

void loop() {
  int v[N]; long sum = 0;
  for (int i = 0; i < N; i++) { v[i] = analogRead(LDR); sum += v[i]; delay(40); }
  for (int i = 1; i < N; i++)                     // ছোট থেকে বড় সাজাও
    for (int j = i; j > 0 && v[j] < v[j - 1]; j--) {
      int t = v[j]; v[j] = v[j - 1]; v[j - 1] = t;
    }
  Serial.printf("গড় %ld · মধ্যমা %d · সবচেয়ে কম %d · বেশি %d\n",
                sum / N, v[N / 2], v[0], v[N - 1]);
  delay(500);
}
