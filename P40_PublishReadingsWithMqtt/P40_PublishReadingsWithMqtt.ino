#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const char* MQTT_HOST = "test.mosquitto.org";
const int   MQTT_PORT = 1883;
const char* TOPIC_BASE = "esp32book/change-this-unique-name";

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
Adafruit_BME280 bme;

unsigned long lastPublish = 0;
unsigned long lastTry = 0;

bool connectMqtt() {
  String clientId = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  Serial.print("Connecting to MQTT... ");
  if (mqtt.connect(clientId.c_str())) {
    Serial.println("MQTT connected");
    return true;
  }
  Serial.print("failed, state ");
  Serial.println(mqtt.state());
  return false;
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
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(2000);
    return;
  }

  if (!mqtt.connected()) {
    if (millis() - lastTry > 5000) {          // try again every 5 seconds
      lastTry = millis();
      connectMqtt();
    }
    return;
  }
  mqtt.loop();                                // keep the connection alive

  if (millis() - lastPublish >= 10000) {
    lastPublish = millis();
    String t = String(bme.readTemperature(), 1);
    String h = String(bme.readHumidity(), 0);
    mqtt.publish((String(TOPIC_BASE) + "/temperature").c_str(), t.c_str());
    mqtt.publish((String(TOPIC_BASE) + "/humidity").c_str(), h.c_str());
    Serial.println("Published " + t + " C, " + h + " %");
  }
}
