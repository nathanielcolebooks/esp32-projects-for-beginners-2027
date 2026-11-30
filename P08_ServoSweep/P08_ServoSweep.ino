const int SERVO_PIN = 18;
const int FREQUENCY = 50;      // servos expect 50 pulses per second
const int RESOLUTION = 16;     // fine control over the pulse width

// Move the arm to an angle from 0 to 180 degrees.
void servoWriteAngle(int angle) {
  angle = constrain(angle, 0, 180);
  int pulseUs = map(angle, 0, 180, 600, 2400);          // pulse width in microseconds
  uint32_t duty = (uint32_t)((uint64_t)pulseUs * 65535 / 20000);  // 20000 us = one 50 Hz period
  ledcWrite(SERVO_PIN, duty);
}

void setup() {
  ledcAttach(SERVO_PIN, FREQUENCY, RESOLUTION);
}

void loop() {
  for (int angle = 0; angle <= 180; angle += 2) {
    servoWriteAngle(angle);
    delay(15);
  }
  for (int angle = 180; angle >= 0; angle -= 2) {
    servoWriteAngle(angle);
    delay(15);
  }
}
