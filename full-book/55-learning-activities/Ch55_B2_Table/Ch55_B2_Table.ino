// অধ্যায় ৫৫ · অনুশীলন B2 – নামতা আর ১ থেকে ১০০-র যোগফল (Serial 115200)
void setup() {
  Serial.begin(115200);
  delay(500);
  int n = 7;                            // যে সংখ্যার নামতা
  for (int i = 1; i <= 10; i++)
    Serial.printf("%d × %d = %d\n", n, i, n * i);
  long sum = 0;
  for (int i = 1; i <= 100; i++) sum += i;
  Serial.printf("১ থেকে ১০০-র যোগফল = %ld (সূত্রে: ১০০ × ১০১ ÷ ২ = %d)\n",
                sum, 100 * 101 / 2);
}

void loop() {}                          // একবারই যথেষ্ট
