const int TOUCH_PIN = 4;      // GPIO 4 is touch channel T0
const int LED_PIN = 17;
int threshold = 30;            // set this between your two readings

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int value = touchRead(TOUCH_PIN);
  digitalWrite(LED_PIN, value < threshold);    // lower value means touched
  Serial.println(value);
  delay(100);
}
