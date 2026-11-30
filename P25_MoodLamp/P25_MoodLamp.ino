#include <Adafruit_NeoPixel.h>

const int LED_PIN = 16;
const int LED_COUNT = 8;
const int POT_PIN = 34;
const int BUTTON_PIN = 33;

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
const int BRIGHTNESS[] = { 20, 60, 110, 8 };     // four steps, low to high, then very low
const int STEPS = 4;
int step = 1;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  strip.begin();
  strip.setBrightness(BRIGHTNESS[step]);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    step = (step + 1) % STEPS;
    strip.setBrightness(BRIGHTNESS[step]);
    delay(250);
    while (digitalRead(BUTTON_PIN) == LOW) delay(10);
  }

  uint16_t hue = map(analogRead(POT_PIN), 0, 4095, 0, 65535);
  uint32_t colour = strip.gamma32(strip.ColorHSV(hue));
  for (int i = 0; i < LED_COUNT; i++) strip.setPixelColor(i, colour);
  strip.show();
  delay(20);
}
