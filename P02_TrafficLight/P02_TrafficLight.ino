const int RED_PIN    = 25;
const int YELLOW_PIN = 26;
const int GREEN_PIN  = 27;

void setLights(bool red, bool yellow, bool green) {
  digitalWrite(RED_PIN, red);
  digitalWrite(YELLOW_PIN, yellow);
  digitalWrite(GREEN_PIN, green);
}

void setup() {
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
}

void loop() {
  setLights(false, false, true);   // go
  delay(5000);
  setLights(false, true, false);   // get ready to stop
  delay(2000);
  setLights(true, false, false);   // stop
  delay(5000);
  setLights(true, true, false);    // red and amber: get ready to go
  delay(1500);
}
