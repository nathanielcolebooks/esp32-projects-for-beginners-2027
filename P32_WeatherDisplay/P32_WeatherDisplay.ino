#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const char* PLACE_NAME = "Lagos";
const float LATITUDE   = 6.5244;
const float LONGITUDE  = 3.3792;
const unsigned long UPDATE_EVERY_MS = 10UL * 60UL * 1000UL;   // 10 minutes

Adafruit_SSD1306 display(128, 64, &Wire, -1);

float tempC = 0, windKmh = 0;
int humidity = 0, weatherCode = 0;
bool haveData = false;
unsigned long lastUpdate = 0;

const char* describeCode(int c) {
  if (c == 0) return "Clear sky";
  if (c <= 3) return "Partly cloudy";
  if (c == 45 || c == 48) return "Fog";
  if (c >= 51 && c <= 57) return "Drizzle";
  if (c >= 61 && c <= 67) return "Rain";
  if (c >= 71 && c <= 77) return "Snow";
  if (c >= 80 && c <= 82) return "Rain showers";
  if (c >= 85 && c <= 86) return "Snow showers";
  if (c >= 95) return "Thunderstorm";
  return "Unknown";
}

bool fetchWeather() {
  String url = "https://api.open-meteo.com/v1/forecast?latitude=" + String(LATITUDE, 4) +
               "&longitude=" + String(LONGITUDE, 4) +
               "&current=temperature_2m,relative_humidity_2m,wind_speed_10m,weather_code";

  WiFiClientSecure client;
  client.setInsecure();                          // see the note in Chapter 13
  HTTPClient https;
  if (!https.begin(client, url)) return false;

  int code = https.GET();
  if (code != HTTP_CODE_OK) {
    Serial.print("HTTP error: ");
    Serial.println(code);
    https.end();
    return false;
  }
  String body = https.getString();
  https.end();

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, body);
  if (err) {
    Serial.print("JSON error: ");
    Serial.println(err.c_str());
    return false;
  }

  tempC       = doc["current"]["temperature_2m"];
  humidity    = doc["current"]["relative_humidity_2m"];
  windKmh     = doc["current"]["wind_speed_10m"];
  weatherCode = doc["current"]["weather_code"];
  return true;
}

void draw() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(PLACE_NAME);

  if (!haveData) {
    display.setCursor(0, 28);
    display.print("Getting weather...");
  } else {
    display.setTextSize(3);
    display.setCursor(0, 14);
    display.print(tempC, 1);
    display.setTextSize(1);
    display.print(" C");
    display.setCursor(0, 42);
    display.print(describeCode(weatherCode));
    display.setCursor(0, 54);
    display.print("Hum ");
    display.print(humidity);
    display.print("%  Wind ");
    display.print(windKmh, 0);
    display.print("km/h");
  }
  display.display();
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }
  draw();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  lastUpdate = millis() - UPDATE_EVERY_MS;       // force an update right away
}

void loop() {
  if (millis() - lastUpdate >= UPDATE_EVERY_MS) {
    lastUpdate = millis();
    if (WiFi.status() == WL_CONNECTED && fetchWeather()) {
      haveData = true;
      Serial.println("Weather updated.");
    }
    draw();
  }
}
