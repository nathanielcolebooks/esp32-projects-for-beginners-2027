const int LDR_PIN = 34;
const int LED_PIN = 4;

const int DARK_BELOW  = 1000;   // switch the light ON below this reading
const int LIGHT_ABOVE = 1400;   // switch the light OFF above this reading

bool isDark = false;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int level = analogRead(LDR_PIN);        // 0 (dark) to 4095 (bright)

  if (!isDark && level < DARK_BELOW) {
    isDark = true;
  } else if (isDark && level > LIGHT_ABOVE) {
    isDark = false;
  }

  digitalWrite(LED_PIN, isDark);
  Serial.printf("light level = %d  dark = %s\n", level, isDark ? "yes" : "no");
  delay(200);
}
