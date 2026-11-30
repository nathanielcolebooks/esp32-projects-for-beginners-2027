// Listing B: SENDER
#include <WiFi.h>
#include <esp_now.h>

// Put the RECEIVER's MAC address here.
uint8_t receiverMac[] = {0x24, 0x6F, 0x28, 0xAA, 0xBB, 0xCC};

typedef struct {
  uint32_t counter;
} Message;

Message msg;
unsigned long lastSend = 0;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW failed to start.");
    while (true) delay(1000);
  }

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receiverMac, 6);
  peer.channel = 0;                     // use the current channel
  peer.encrypt = false;
  if (esp_now_add_peer(&peer) != ESP_OK) {
    Serial.println("Could not add the receiver.");
    while (true) delay(1000);
  }
  msg.counter = 0;
}

void loop() {
  if (millis() - lastSend >= 1000) {
    lastSend = millis();
    msg.counter++;
    esp_err_t result = esp_now_send(receiverMac, (uint8_t*)&msg, sizeof(msg));
    Serial.println(result == ESP_OK ? "queued" : "send error");
  }
}
