#include <Preferences.h>

Preferences prefs;

const int LED_PIN = 4;
const int BUTTON_PIN = 27;
const int LEVELS[] = { 0, 16, 64, 160, 255 };     // five brightness levels
const int LEVEL_COUNT = 5;
int level = 2;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  ledcAttach(LED_PIN, 5000, 8);

  prefs.begin("settings", false);                      // open our private area
  unsigned int boots = prefs.getUInt("boots", 0) + 1;  // read, default 0
  prefs.putUInt("boots", boots);                       // save the new count
  level = prefs.getInt("level", 2);                    // read the saved level
  prefs.end();

  Serial.printf("Boot number %u, saved brightness level %d\n", boots, level);
  ledcWrite(LED_PIN, LEVELS[level]);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    level = (level + 1) % LEVEL_COUNT;
    ledcWrite(LED_PIN, LEVELS[level]);

    prefs.begin("settings", false);
    prefs.putInt("level", level);                      // save only when it changes
    prefs.end();

    Serial.printf("Brightness level %d saved\n", level);
    delay(300);
    while (digitalRead(BUTTON_PIN) == LOW) delay(10);  // wait for release
  }
}
