// অধ্যায় ২৬ – দুই মোটর: Serial Monitor থেকে রোবটের মতো চালানো
// সংযোগ: ENA 32, IN1 33, IN2 25 (বাঁ মোটর) · IN3 26, IN4 27, ENB 13 (ডান মোটর)
//        দুই EN জাম্পার খোলা · GND একসঙ্গে · Serial: 115200, "Newline"
const int ENA = 32, IN1 = 33, IN2 = 25;
const int IN3 = 26, IN4 = 27, ENB = 13;
const int MAX_DUTY = 255;           // ৯ V অ্যালকালাইন হলে 200
int speed = 160;                    // শুরুর গতি (০–MAX_DUTY)

void drive(int pinA, int pinB, int en, int s) {   // একটি মোটর: −MAX…+MAX
  s = constrain(s, -MAX_DUTY, MAX_DUTY);
  digitalWrite(pinA, s > 0 ? HIGH : LOW);
  digitalWrite(pinB, s < 0 ? HIGH : LOW);
  analogWrite(en, abs(s));
}

void move(int left, int right) {
  drive(IN1, IN2, ENA, left);
  drive(IN3, IN4, ENB, right);
}

void setup() {
  Serial.begin(115200);
  int outs[] = {IN1, IN2, IN3, IN4};
  for (int p : outs) pinMode(p, OUTPUT);
  move(0, 0);
  Serial.println("w সামনে · s পেছনে · a বাঁয়ে · d ডানে · q ঘোরা · x থামো · +/− গতি");
}

void loop() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  if (cmd.length() == 0) return;
  char c = cmd.charAt(0);
  switch (c) {
    case 'w': move(speed, speed);           break;   // দুই চাকা সামনে
    case 's': move(-speed, -speed);         break;   // দুই চাকা পেছনে
    case 'a': move(speed / 3, speed);       break;   // বাঁ চাকা ধীরে: বাঁয়ে বাঁক
    case 'd': move(speed, speed / 3);       break;   // ডান চাকা ধীরে: ডানে বাঁক
    case 'q': move(-speed, speed);          break;   // দুই চাকা উল্টো: জায়গায় ঘোরা
    case 'x': move(0, 0);                   break;
    case '+': speed = min(speed + 20, MAX_DUTY); break;
    case '-': speed = max(speed - 20, 0);   break;
    default:  Serial.println("বুঝিনি।");    return;
  }
  Serial.printf("আদেশ '%c' · গতি %d/255\n", c, speed);
}
