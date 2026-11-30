#include <Adafruit_NeoPixel.h>

const int LED_PIN = 16;
const int LED_COUNT = 8;

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
uint16_t offset = 0;

void setup() {
  strip.begin();
  strip.setBrightness(40);     // 0 to 255; keep it low on USB power
  strip.show();                // start with everything off
}

void loop() {
  for (int i = 0; i < LED_COUNT; i++) {
    uint16_t hue = offset + i * (65536 / LED_COUNT);          // spread the rainbow along the strip
    strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(hue)));
  }
  strip.show();                // send the colours to the LEDs
  offset += 256;               // rotate the rainbow a little
  delay(20);
}
