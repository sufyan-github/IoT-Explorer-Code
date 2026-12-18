// অধ্যায় ৩১ – প্রথম আপলোড: বোর্ডের নীল LED মিটমিট, আর Serial-এ গণনা
// সংযোগ: কোনো তার লাগবে না (অনেক ৩০-পিন বোর্ডে নীল LED GPIO 2-এ) · Serial: 115200
const int LED_PIN = 2;               // এই বোর্ডে LED_BUILTIN সংজ্ঞায়িত নেই, তাই নিজে লিখি
int count = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("হ্যালো! আমার প্রথম আপলোড সফল।");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
  delay(500);
  count = count + 1;
  Serial.printf("মিটমিট %d\n", count);
}
