#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <time.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* WRITE_KEY     = "YOUR_WRITE_KEY";
const char* TIME_ZONE     = "WAT-1";

const int BUTTON_PIN = 13;
const unsigned long READ_EVERY_MS   = 2000;
const unsigned long DRAW_EVERY_MS   = 500;
const unsigned long UPLOAD_EVERY_MS = 60000;

Adafruit_BME280 bme;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

float temperature = 0, humidity = 0, pressure = 0;
int page = 0;                       // 0 = clock, 1 = readings, 2 = status
bool lastUploadOk = false;
unsigned long lastRead = 0, lastDraw = 0, lastUpload = 0;
bool lastButton = HIGH;
unsigned long lastButtonChange = 0;

void readSensors() {
  temperature = bme.readTemperature();
  humidity    = bme.readHumidity();
  pressure    = bme.readPressure() / 100.0F;
}

bool uploadData() {
  if (WiFi.status() != WL_CONNECTED) return false;
  String url = "https://api.thingspeak.com/update?api_key=" + String(WRITE_KEY) +
               "&field1=" + String(temperature, 1) +
               "&field2=" + String(humidity, 1) +
               "&field3=" + String(pressure, 1);
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient https;
  if (!https.begin(client, url)) return false;
  int code = https.GET();
  String reply = https.getString();
  https.end();
  return (code == HTTP_CODE_OK && reply != "0");
}

void drawClock() {
  struct tm t;
  display.setTextColor(SSD1306_WHITE);
  if (!getLocalTime(&t, 50)) {
    display.setTextSize(1);
    display.setCursor(0, 28);
    display.print("Syncing time...");
    return;
  }
  char timeText[12], dateText[24];
  strftime(timeText, sizeof(timeText), "%H:%M:%S", &t);
  strftime(dateText, sizeof(dateText), "%a %d %b %Y", &t);
  display.setTextSize(2);
  display.setCursor(16, 14);
  display.print(timeText);
  display.setTextSize(1);
  display.setCursor(22, 44);
  display.print(dateText);
}

void drawReadings() {
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print(temperature, 1);
  display.print(" C");
  display.setCursor(0, 22);
  display.print(humidity, 0);
  display.print(" %");
  display.setCursor(0, 44);
  display.print(pressure, 0);
  display.setTextSize(1);
  display.print(" hPa");
}

void drawStatus() {
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Wi-Fi: ");
  display.print(WiFi.status() == WL_CONNECTED ? "connected" : "OFFLINE");
  display.setCursor(0, 14);
  display.print("Signal: ");
  display.print(WiFi.RSSI());
  display.print(" dBm");
  display.setCursor(0, 28);
  display.print("Last upload: ");
  display.print(lastUploadOk ? "OK" : "failed");
}

void draw() {
  display.clearDisplay();
  if (page == 0) drawClock();
  else if (page == 1) drawReadings();
  else drawStatus();
  display.display();
}

void checkButton() {
  bool b = digitalRead(BUTTON_PIN);
  if (b != lastButton && millis() - lastButtonChange > 30) {
    lastButtonChange = millis();
    lastButton = b;
    if (b == LOW) {
      page = (page + 1) % 3;
      draw();
    }
  }
}

void keepWiFiAlive() {
  static unsigned long lastCheck = 0;
  if (millis() - lastCheck < 10000) return;
  lastCheck = millis();
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }
  if (!bme.begin(0x76)) {
    Serial.println("BME280 not found.");
    while (true) delay(1000);
  }
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  readSensors();
  lastUpload = millis() - UPLOAD_EVERY_MS + 15000;   // first upload after 15 seconds
}

void loop() {
  unsigned long now = millis();

  static bool timeStarted = false;
  if (!timeStarted && WiFi.status() == WL_CONNECTED) {
    timeStarted = true;                  // ask for the time once Wi-Fi is up
    configTzTime(TIME_ZONE, "pool.ntp.org", "time.google.com");
  }

  if (now - lastRead >= READ_EVERY_MS)     { lastRead = now;   readSensors(); }
  if (now - lastDraw >= DRAW_EVERY_MS)     { lastDraw = now;   draw(); }
  if (now - lastUpload >= UPLOAD_EVERY_MS) { lastUpload = now; lastUploadOk = uploadData(); }

  checkButton();
  keepWiFiAlive();
}
