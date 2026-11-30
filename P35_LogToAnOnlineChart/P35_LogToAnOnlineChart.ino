#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* WRITE_KEY     = "YOUR_WRITE_KEY";

const unsigned long UPLOAD_EVERY_MS = 60UL * 1000UL;   // once a minute

Adafruit_BME280 bme;
unsigned long lastUpload = 0;

bool upload(float temperature, float humidity) {
  String url = "https://api.thingspeak.com/update?api_key=" + String(WRITE_KEY) +
               "&field1=" + String(temperature, 1) +
               "&field2=" + String(humidity, 1);

  WiFiClientSecure client;
  client.setInsecure();               // see Chapter 13; the key is a write-only key
  HTTPClient https;
  if (!https.begin(client, url)) return false;

  int code = https.GET();
  String reply = https.getString();   // the new entry number, or 0 on failure
  https.end();

  if (code == HTTP_CODE_OK && reply != "0") {
    Serial.print("Upload OK, entry ");
    Serial.println(reply);
    return true;
  }
  Serial.print("Upload failed. HTTP ");
  Serial.print(code);
  Serial.print(", reply ");
  Serial.println(reply);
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
  lastUpload = millis() - UPLOAD_EVERY_MS;          // upload straight away
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(2000);
    return;
  }
  if (millis() - lastUpload >= UPLOAD_EVERY_MS) {
    lastUpload = millis();
    upload(bme.readTemperature(), bme.readHumidity());
  }
}
