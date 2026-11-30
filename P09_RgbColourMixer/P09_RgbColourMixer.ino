const int PIN_R = 25, PIN_G = 26, PIN_B = 27;
const int BUTTON_PIN = 33;
const int POT_PIN = 34;

// Red, green and blue levels (0-255) for each colour
const uint8_t COLORS[][3] = {
  {255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 200, 0},
  {0, 255, 255}, {255, 0, 255}, {255, 255, 255}, {0, 0, 0}
};
const char* NAMES[] = { "red", "green", "blue", "yellow", "cyan", "magenta", "white", "off" };
const int COLOR_COUNT = 8;
int colorIndex = 0;

void showColor() {
  int brightness = map(analogRead(POT_PIN), 0, 4095, 0, 255);
  ledcWrite(PIN_R, COLORS[colorIndex][0] * brightness / 255);
  ledcWrite(PIN_G, COLORS[colorIndex][1] * brightness / 255);
  ledcWrite(PIN_B, COLORS[colorIndex][2] * brightness / 255);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  ledcAttach(PIN_R, 5000, 8);
  ledcAttach(PIN_G, 5000, 8);
  ledcAttach(PIN_B, 5000, 8);
  Serial.println("Press the button for the next colour.");
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {          // pressed
    colorIndex = (colorIndex + 1) % COLOR_COUNT;
    Serial.println(NAMES[colorIndex]);
    delay(250);                                  // crude debounce
    while (digitalRead(BUTTON_PIN) == LOW) delay(10);
  }
  showColor();
  delay(20);
}
