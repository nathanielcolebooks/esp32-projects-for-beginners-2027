const int PIR_PIN = 13;
const int LED_PIN = 4;
const int BUZZER_PIN = 25;

void alarm() {
  for (int i = 0; i < 6; i++) {
    ledcWriteTone(BUZZER_PIN, 1800);
    digitalWrite(LED_PIN, HIGH);
    delay(150);
    ledcWriteTone(BUZZER_PIN, 0);
    digitalWrite(LED_PIN, LOW);
    delay(150);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  ledcAttach(BUZZER_PIN, 2000, 8);

  Serial.println("Warming up the sensor. Keep still for 60 seconds...");
  for (int s = 60; s > 0; s--) {
    if (s % 10 == 0) Serial.printf("%d seconds left\n", s);
    delay(1000);
  }
  Serial.println("Ready.");
}

void loop() {
  if (digitalRead(PIR_PIN) == HIGH) {
    Serial.println("Motion detected!");
    alarm();
  }
  delay(50);
}
