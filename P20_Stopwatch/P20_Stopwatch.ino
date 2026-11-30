#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

const int START_PIN = 33;
const int RESET_PIN = 32;

bool running = false;
unsigned long startMs = 0;        // when the current run began
unsigned long elapsedMs = 0;      // time already counted from earlier runs
bool wasStartHigh = true;
bool wasResetHigh = true;
unsigned long lastPress = 0;

void setup() {
  Serial.begin(115200);
  pinMode(START_PIN, INPUT_PULLUP);
  pinMode(RESET_PIN, INPUT_PULLUP);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  bool startHigh = digitalRead(START_PIN);
  bool resetHigh = digitalRead(RESET_PIN);

  if (millis() - lastPress > 200) {                       // ignore bounce
    if (!startHigh && wasStartHigh) {                     // Start/Stop pressed
      if (running) {
        elapsedMs += millis() - startMs;                  // stop: save the time so far
        running = false;
      } else {
        startMs = millis();                               // start: note the time
        running = true;
      }
      lastPress = millis();
    }
    if (!resetHigh && wasResetHigh) {                     // Reset pressed
      running = false;
      elapsedMs = 0;
      lastPress = millis();
    }
  }
  wasStartHigh = startHigh;
  wasResetHigh = resetHigh;

  unsigned long total = elapsedMs + (running ? millis() - startMs : 0);
  char text[16];
  snprintf(text, sizeof(text), "%02lu:%02lu.%02lu",
           total / 60000, (total / 1000) % 60, (total / 10) % 100);

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(running ? "RUNNING" : "STOPPED");
  display.setTextSize(3);
  display.setCursor(4, 24);
  display.print(text);
  display.display();
}
