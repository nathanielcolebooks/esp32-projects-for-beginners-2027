#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

const int POT_PIN = 34;
const int GRAPH_TOP = 12;      // the graph uses rows 12 to 63
const int GRAPH_BOTTOM = 63;
int samples[128];              // one reading for every column of pixels

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }
  display.setTextColor(SSD1306_WHITE);
  for (int i = 0; i < 128; i++) samples[i] = 0;
}

void loop() {
  // Shift every reading one place to the left, then add the newest on the right.
  memmove(samples, samples + 1, 127 * sizeof(int));
  samples[127] = analogRead(POT_PIN);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("Value: ");
  display.print(samples[127]);

  for (int x = 0; x < 127; x++) {
    int y1 = map(samples[x],     0, 4095, GRAPH_BOTTOM, GRAPH_TOP);
    int y2 = map(samples[x + 1], 0, 4095, GRAPH_BOTTOM, GRAPH_TOP);
    display.drawLine(x, y1, x + 1, y2, SSD1306_WHITE);
  }
  display.display();
  delay(30);
}
