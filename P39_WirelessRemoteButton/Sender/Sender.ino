// SENDER
#include <WiFi.h>
#include <esp_now.h>

uint8_t receiverMac[] = {0x24, 0x6F, 0x28, 0xAA, 0xBB, 0xCC};   // change this

const int BUTTON_PIN = 13;

typedef struct {
  uint8_t ledOn;          // 1 = on, 0 = off
} Command;

Command cmd;
bool ledState = false;
bool lastButton = HIGH;
unsigned long lastChange = 0;

void sendState() {
  cmd.ledOn = ledState ? 1 : 0;
  esp_err_t r = esp_now_send(receiverMac, (uint8_t*)&cmd, sizeof(cmd));
  Serial.println(r == ESP_OK ? "state queued" : "send error");
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW failed to start.");
    while (true) delay(1000);
  }
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receiverMac, 6);
  peer.channel = 0;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
}

void loop() {
  bool button = digitalRead(BUTTON_PIN);
  if (button != lastButton && millis() - lastChange > 30) {   // 30 ms debounce
    lastChange = millis();
    lastButton = button;
    if (button == LOW) {                                      // pressed
      ledState = !ledState;
      sendState();
    }
  }
}
