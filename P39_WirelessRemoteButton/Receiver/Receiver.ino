// RECEIVER
#include <WiFi.h>
#include <esp_now.h>

const int LED_PIN = 4;

typedef struct {
  uint8_t ledOn;
} Command;

volatile bool gotCommand = false;
volatile uint8_t wantedState = 0;

void onReceive(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  if (len != sizeof(Command)) return;
  wantedState = data[0];
  gotCommand = true;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW failed to start.");
    while (true) delay(1000);
  }
  esp_now_register_recv_cb(onReceive);
}

void loop() {
  if (gotCommand) {
    gotCommand = false;
    digitalWrite(LED_PIN, wantedState ? HIGH : LOW);
    Serial.println(wantedState ? "LED on" : "LED off");
  }
}
