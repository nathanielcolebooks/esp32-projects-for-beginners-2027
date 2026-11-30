const int POT_PIN = 34;     // an ADC1 pin, safe to use with Wi-Fi
const int LED_PIN = 4;

void setup() {
  Serial.begin(115200);
  ledcAttach(LED_PIN, 5000, 8);
}

void loop() {
  int raw = analogRead(POT_PIN);              // 0 to 4095
  int duty = map(raw, 0, 4095, 0, 255);       // squeeze into 0 to 255
  ledcWrite(LED_PIN, duty);
  Serial.printf("raw=%d  duty=%d\n", raw, duty);
  delay(50);
}
