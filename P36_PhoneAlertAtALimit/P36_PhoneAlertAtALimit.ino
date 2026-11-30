#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* NTFY_TOPIC    = "esp32-change-this-to-a-long-random-name";

const float LIMIT_C       = 30.0;     // alert above this
const float RESET_MARGIN  = 1.0;      // must fall this far below before re-arming
const unsigned long MIN_GAP_MS = 10UL * 60UL * 1000UL;   // at most one alert per 10 minutes

Adafruit_BME280 bme;
bool alarmActive = false;
unsigned long lastAlert = 0;
unsigned long lastRead = 0;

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
  Serial.print("ntfy reply: ");
  Serial.println(code);
  return code == 200;
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!bme.begin(0x76)) {
    Serial.println("BME280 not found.");
    while (true) delay(1000);
  }
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println("Ready.");
}

void loop() {
  if (millis() - lastRead < 5000) return;      // read every 5 seconds
  lastRead = millis();

  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    return;
  }

  float t = bme.readTemperature();
  Serial.print("Temperature: ");
  Serial.println(t, 1);

  if (!alarmActive && t > LIMIT_C) {
    if (lastAlert == 0 || millis() - lastAlert >= MIN_GAP_MS) {
      if (sendNtfy("Temperature alert", "Temperature is " + String(t, 1) + " C", "high", "warning")) {
        alarmActive = true;
        lastAlert = millis();
      }
    }
  } else if (alarmActive && t < LIMIT_C - RESET_MARGIN) {
    sendNtfy("Back to normal", "Temperature is " + String(t, 1) + " C", "default", "white_check_mark");
    alarmActive = false;
  }
}
