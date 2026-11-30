const int LED_PIN = 4;
const int FREQUENCY = 5000;   // 5000 on/off cycles per second
const int RESOLUTION = 8;     // 8 bits: duty runs from 0 to 255

void setup() {
  ledcAttach(LED_PIN, FREQUENCY, RESOLUTION);
}

void loop() {
  for (int duty = 0; duty <= 255; duty++) {      // brighter
    ledcWrite(LED_PIN, duty);
    delay(8);
  }
  for (int duty = 255; duty >= 0; duty--) {      // dimmer
    ledcWrite(LED_PIN, duty);
    delay(8);
  }
}
