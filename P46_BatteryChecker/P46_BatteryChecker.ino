#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int BATTERY_PIN = 35;                  // input-only, ADC1: safe to use
const float GOOD_ABOVE = 1.30;               // volts, for ordinary alkaline cells
const float WEAK_ABOVE = 1.10;

Adafruit_SSD1306 display(128, 64, &Wire, -1);

float readVolts() {
  uint32_t total = 0;
  for (int i = 0; i < 16; i++) {
    total += analogReadMilliVolts(BATTERY_PIN);
    delay(5);
  }
  return (total / 16.0) / 1000.0;            // average, then millivolts to volts
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }
}

void loop() {
  float v = readVolts();
  const char* verdict = (v >= GOOD_ABOVE) ? "GOOD" : (v >= WEAK_ABOVE) ? "WEAK" : "FLAT";
  if (v < 0.3) verdict = "NO CELL";

  int barWidth = constrain((int)((v - 1.0) / 0.6 * 120), 0, 120);   // 1.0 V to 1.6 V

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(3);
  display.setCursor(0, 0);
  display.print(v, 2);
  display.setTextSize(1);
  display.print(" V");
  display.setTextSize(2);
  display.setCursor(0, 30);
  display.print(verdict);
  display.drawRect(0, 52, 124, 10, SSD1306_WHITE);
  display.fillRect(2, 54, barWidth, 6, SSD1306_WHITE);
  display.display();

  Serial.print(v, 3);
  Serial.println(" V");
  delay(500);
}
