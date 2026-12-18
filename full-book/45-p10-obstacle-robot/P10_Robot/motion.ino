// P10 – motion.ino: দুই চাকা, ট্রিমসহ (অধ্যায় ২৬)

void motor(int pinA, int pinB, int en, int s) {   // −255…+255
  s = constrain(s, -255, 255);
  digitalWrite(pinA, s > 0 ? HIGH : LOW);
  digitalWrite(pinB, s < 0 ? HIGH : LOW);
  analogWrite(en, abs(s));
}

void drive(int l, int r) {          // ট্রিম: দুই মোটরের সামান্য পার্থক্য মেলানো
  motor(IN1, IN2, ENA, l * (100 + trim) / 100);
  motor(IN3, IN4, ENB, r * (100 - trim) / 100);
}

void stopMotors() { drive(0, 0); }  // EN = 0: গড়িয়ে থামা
