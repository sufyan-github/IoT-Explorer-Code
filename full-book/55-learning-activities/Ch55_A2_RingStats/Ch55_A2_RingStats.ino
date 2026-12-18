// অধ্যায় ৫৫ · অনুশীলন A2 – বৃত্তাকার খাতা: শেষ ৬০ s-এর আলো; কম, বেশি, গড়, ধারা
// সংযোগ: LDR AO → 34
const int LDR = 34, N = 60;
int ring[N], head = 0, count = 0;

int at(int i) { return ring[(head - count + i + N) % N]; }   // ০ = সবচেয়ে পুরোনো

void setup() { Serial.begin(115200); }

void loop() {
  static unsigned long tSample = 0, tReport = 0;
  unsigned long now = millis();
  if (now - tSample >= 1000) {
    tSample = now;
    ring[head] = analogRead(LDR);
    head = (head + 1) % N;
    if (count < N) count++;
  }
  if (now - tReport >= 10000 && count > 0) {
    tReport = now;
    int lo = 4095, hi = 0; long sum = 0;
    for (int i = 0; i < count; i++) {
      lo = min(lo, at(i)); hi = max(hi, at(i)); sum += at(i);
    }
    int half = count / 2; long a = 0, b = 0;     // প্রথম অর্ধেক বনাম শেষ অর্ধেক
    for (int i = 0; i < half; i++) { a += at(i); b += at(count - 1 - i); }
    const char *trend = !half ? "--"
                      : b > a * 1.05 ? "বাড়ছে" : b < a * 0.95 ? "কমছে" : "স্থির";
    Serial.printf("%d মাপ · কম %d · বেশি %d · গড় %ld · ধারা %s\n",
                  count, lo, hi, sum / count, trend);
  }
}
