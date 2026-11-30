const int LED_PIN = 4;

// Turn the LED on for a given time, then off, with a short gap.
void flash(int onMs) {
  digitalWrite(LED_PIN, HIGH);
  delay(onMs);
  digitalWrite(LED_PIN, LOW);
  delay(200);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  Serial.println("S O S");
  for (int i = 0; i < 3; i++) flash(200);   // S: three short
  delay(300);
  for (int i = 0; i < 3; i++) flash(600);   // O: three long
  delay(300);
  for (int i = 0; i < 3; i++) flash(200);   // S: three short
  delay(2000);                              // rest before repeating
}
