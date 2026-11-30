const int LED_PIN = 4;
const int BUTTON_PIN = 27;
const unsigned long DEBOUNCE_MS = 30;

bool ledOn = false;
bool lastReading = HIGH;     // what the pin read last time
bool stableState = HIGH;     // the settled, trusted state
unsigned long lastChange = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {        // the pin changed: start the timer
    lastChange = millis();
    lastReading = reading;
  }

  // Only trust the change once it has stayed the same for DEBOUNCE_MS.
  if (millis() - lastChange > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;
    if (stableState == LOW) {          // LOW means the button is pressed
      ledOn = !ledOn;                  // flip on/off
      digitalWrite(LED_PIN, ledOn);
      Serial.println(ledOn ? "LED on" : "LED off");
    }
  }
}
