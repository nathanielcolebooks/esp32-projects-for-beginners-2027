#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* NTFY_TOPIC    = "esp32-change-this-to-a-long-random-name";

const int REED_PIN = 13;
const int LED_PIN  = 4;

bool doorOpen = false;
bool lastReading = false;
unsigned long changedAt = 0;

bool sendNtfy(const String& title, const String& message, const char* priority, const char* tags) {
  String url = "https://ntfy.sh/" + String(NTFY_TOPIC);
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient https;
  if (!https.begin(client, url)) return false;
  https.addHeader("Title", title);
  https.addHeader("Priority", priority);
  https.addHeader("Tags", tags);
  int code = https.POST(message);
  https.end();
  return code == 200;
}

void setup() {
  Serial.begin(115200);
  pinMode(REED_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  doorOpen = (digitalRead(REED_PIN) == HIGH);    // HIGH = magnet away = open
  lastReading = doorOpen;
  digitalWrite(LED_PIN, doorOpen);
  Serial.println(doorOpen ? "Start: open" : "Start: closed");
}

void loop() {
  bool reading = (digitalRead(REED_PIN) == HIGH);

  if (reading != lastReading) {                  // something changed
    lastReading = reading;
    changedAt = millis();
  }

  // Accept the change only after it has been steady for 100 ms (debounce).
  if (reading != doorOpen && millis() - changedAt > 100) {
    doorOpen = reading;
    digitalWrite(LED_PIN, doorOpen);
    Serial.println(doorOpen ? "open" : "closed");

    if (WiFi.status() == WL_CONNECTED) {
      if (doorOpen) sendNtfy("Door opened", "The door is open.", "high", "door");
      else          sendNtfy("Door closed", "The door is closed.", "default", "lock");
    }
  }
}
