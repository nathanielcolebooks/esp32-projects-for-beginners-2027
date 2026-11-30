#include <Adafruit_NeoPixel.h>

const int LED_PIN = 16;
const int LED_COUNT = 8;
const int POT_PIN = 34;

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin();
  strip.setBrightness(40);
  strip.show();
}

void loop() {
  int lit = map(analogRead(POT_PIN), 0, 4095, 0, LED_COUNT);   // 0 to 8 LEDs

  for (int i = 0; i < LED_COUNT; i++) {
    if (i >= lit) {
      strip.setPixelColor(i, 0);                              // off
    } else if (i < 4) {
      strip.setPixelColor(i, strip.Color(0, 255, 0));          // green
    } else if (i < 6) {
      strip.setPixelColor(i, strip.Color(255, 160, 0));        // amber
    } else {
      strip.setPixelColor(i, strip.Color(255, 0, 0));          // red
    }
  }
  strip.show();
  delay(30);
}
