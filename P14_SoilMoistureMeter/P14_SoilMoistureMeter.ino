const int SOIL_PIN = 35;

// Replace these two numbers with your own readings (see step 3).
const int DRY_VALUE = 3000;    // reading in dry air
const int WET_VALUE = 1300;    // reading in water

void setup() {
  Serial.begin(115200);
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  int percent = map(raw, DRY_VALUE, WET_VALUE, 0, 100);   // dry -> 0, wet -> 100
  percent = constrain(percent, 0, 100);

  const char* state = "OK";
  if (percent < 30) state = "Dry - water soon";
  else if (percent > 75) state = "Very wet";

  Serial.printf("raw=%d  moisture=%d%%  (%s)\n", raw, percent, state);
  delay(1000);
}
