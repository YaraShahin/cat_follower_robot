// Motor test for a 4WD robot: Arduino Uno/Nano + L298N.
// The two motors on each side are wired in parallel to one L298N channel.
//
// Wiring (remove the ENA and ENB jumpers on the L298N first):
//   ENA -> D5   IN1 -> D7   IN2 -> D8    left side  (OUT1, OUT2)
//   ENB -> D6   IN3 -> D9   IN4 -> D10   right side (OUT3, OUT4)
//   Battery + -> L298N 12V terminal
//   Battery - -> L298N GND, and L298N GND -> Arduino GND
//   Power the Arduino over USB. Do not connect the L298N 5V pin to it.
//
// Put the robot on a stand so the wheels are off the ground.
// Serial Monitor at 115200 baud:
//   f forward   b backward   l left side only   r right side only
//   s stop      t full test  1-9 speed
// Every move stops by itself after 2 seconds.

const uint8_t ENA = 5, IN1 = 7, IN2 = 8;
const uint8_t ENB = 6, IN3 = 9, IN4 = 10;

const unsigned long RUN_MS = 2000;

int speedPwm = 170;  // 0-255
bool running = false;
unsigned long startedAt = 0;

void setSide(uint8_t en, uint8_t inA, uint8_t inB, int pwm) {
  digitalWrite(inA, pwm > 0 ? HIGH : LOW);
  digitalWrite(inB, pwm < 0 ? HIGH : LOW);
  analogWrite(en, abs(pwm));
}

void drive(int left, int right) {
  setSide(ENA, IN1, IN2, left);
  setSide(ENB, IN3, IN4, right);
  running = left != 0 || right != 0;
  startedAt = millis();
}

void testStep(const __FlashStringHelper *name, int left, int right) {
  Serial.println(name);
  drive(left, right);
  delay(RUN_MS);
  drive(0, 0);
  delay(700);
}

void fullTest() {
  testStep(F("Left side forward"), speedPwm, 0);
  testStep(F("Left side backward"), -speedPwm, 0);
  testStep(F("Right side forward"), 0, speedPwm);
  testStep(F("Right side backward"), 0, -speedPwm);
  testStep(F("Both forward"), speedPwm, speedPwm);
  Serial.println(F("Test finished"));
}

void setup() {
  const uint8_t pins[] = {ENA, IN1, IN2, ENB, IN3, IN4};
  for (uint8_t pin : pins) pinMode(pin, OUTPUT);
  drive(0, 0);
  Serial.begin(115200);
  Serial.println(F("Ready: f b l r s t, or 1-9 for speed"));
}

void loop() {
  if (running && millis() - startedAt >= RUN_MS) drive(0, 0);
  if (!Serial.available()) return;

  char c = Serial.read();
  if (c >= '1' && c <= '9') {
    speedPwm = map(c - '0', 1, 9, 90, 255);
    Serial.print(F("Speed PWM: "));
    Serial.println(speedPwm);
    return;
  }
  switch (c) {
    case 'f': drive(speedPwm, speedPwm); break;
    case 'b': drive(-speedPwm, -speedPwm); break;
    case 'l': drive(speedPwm, 0); break;
    case 'r': drive(0, speedPwm); break;
    case 's': drive(0, 0); break;
    case 't': fullTest(); break;
  }
}
