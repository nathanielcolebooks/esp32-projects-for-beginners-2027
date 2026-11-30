const int LED_PIN = 4;
const int BUTTON_PIN = 27;

bool pressed() {
  return digitalRead(BUTTON_PIN) == LOW;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  randomSeed(esp_random());          // a different order every time
  Serial.println("Press the button to start.");
}

void loop() {
  while (!pressed()) delay(10);      // wait for a press to start
  while (pressed()) delay(10);       // wait for the button to be released
  delay(300);

  Serial.println("Get ready...");
  unsigned long waitMs = random(2000, 5001);
  unsigned long t0 = millis();
  bool early = false;
  while (millis() - t0 < waitMs) {   // wait, but watch for cheating
    if (pressed()) { early = true; break; }
  }

  if (early) {
    Serial.println("Too early! Wait for the light.");
    while (pressed()) delay(10);
    delay(1000);
    Serial.println("Press the button to try again.");
    return;
  }

  digitalWrite(LED_PIN, HIGH);       // GO!
  unsigned long start = millis();
  while (!pressed()) { }             // wait for the press
  unsigned long reaction = millis() - start;
  digitalWrite(LED_PIN, LOW);

  Serial.printf("Your reaction time: %lu ms\n", reaction);
  Serial.println("Press the button to play again.");
  while (pressed()) delay(10);
}
