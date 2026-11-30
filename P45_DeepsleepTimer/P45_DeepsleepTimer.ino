#include <esp_sleep.h>

const int LED_PIN = 4;
const int WAKE_PIN = 13;                      // button; an RTC-capable pin
const uint64_t SLEEP_SECONDS = 30;

RTC_DATA_ATTR int wakeCount = 0;              // survives deep sleep

void setup() {
  Serial.begin(115200);
  delay(500);                                 // let the Serial Monitor catch up
  wakeCount++;

  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  Serial.print("Wake number ");
  Serial.print(wakeCount);
  Serial.print(", reason: ");
  switch (cause) {
    case ESP_SLEEP_WAKEUP_TIMER: Serial.println("timer");  break;
    case ESP_SLEEP_WAKEUP_EXT0:  Serial.println("button"); break;
    default:                     Serial.println("power-on or reset"); break;
  }

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  delay(300);
  digitalWrite(LED_PIN, LOW);

  esp_sleep_enable_timer_wakeup(SLEEP_SECONDS * 1000000ULL);   // in microseconds
  esp_sleep_enable_ext0_wakeup((gpio_num_t)WAKE_PIN, 0);       // wake when the pin goes LOW

  Serial.println("Going to sleep now.");
  Serial.flush();                             // finish printing first
  esp_deep_sleep_start();
}

void loop() {
  // Never reached. The board is asleep.
}
