// Project 0: Hello and blink
const int LED_PIN = 2;   // the blue on-board LED on many ESP32 boards

void setup() {
  Serial.begin(115200);          // start talking to the computer
  pinMode(LED_PIN, OUTPUT);      // make the LED pin an output
  Serial.println("ESP32 is awake!");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);   // light on
  Serial.println("LED on");
  delay(1000);                   // wait one second
  digitalWrite(LED_PIN, LOW);    // light off
  Serial.println("LED off");
  delay(1000);
}
