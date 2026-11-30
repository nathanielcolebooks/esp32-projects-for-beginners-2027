// Listing C: RECEIVER
#include <WiFi.h>
#include <esp_now.h>

const int LED_PIN = 4;

typedef struct {
  uint32_t counter;
} Message;

Message msg;
volatile bool newMessage = false;
uint8_t senderMac[6];

// Called by the system when a message arrives. Keep it short.
void onReceive(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  if (len != sizeof(Message)) return;
  memcpy(&msg, data, sizeof(msg));
  memcpy(senderMac, info->src_addr, 6);
  newMessage = true;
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
  Serial.println("Waiting for messages...");
}

void loop() {
  if (newMessage) {
    newMessage = false;
    char mac[18];
    snprintf(mac, sizeof(mac), "%02X:%02X:%02X:%02X:%02X:%02X",
             senderMac[0], senderMac[1], senderMac[2], senderMac[3], senderMac[4], senderMac[5]);
    Serial.print("From ");
    Serial.print(mac);
    Serial.print("  counter ");
    Serial.println(msg.counter);

    digitalWrite(LED_PIN, HIGH);
    delay(80);
    digitalWrite(LED_PIN, LOW);
  }
}
