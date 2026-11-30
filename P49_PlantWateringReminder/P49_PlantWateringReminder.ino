#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* NTFY_TOPIC    = "esp32-change-this-to-a-long-random-name";

const bool CALIBRATE = true;           // true: print raw readings for calibration
const int DRY_RAW = 2900;              // sensor in air (your own number)
const int WET_RAW = 1300;              // sensor in water (your own number)

const int SOIL_PIN = 34;               // ADC1: works with Wi-Fi
const int LED_PIN  = 4;

const int DRY_BELOW_PERCENT  = 30;     // alert below this
const int HAPPY_ABOVE_PERCENT = 45;    // recovered above this
const unsigned long MIN_ALERT_GAP_MS = 12UL * 60UL * 60UL * 1000UL;   // 12 hours

Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool needsWater = false;
unsigned long lastAlert = 0;
unsigned long lastRead = 0;

int readRaw() {
  long total = 0;
  for (int i = 0; i < 16; i++) {
    total += analogRead(SOIL_PIN);
    delay(5);
  }
  return total / 16;
}

int toPercent(int raw) {
  long p = map(raw, DRY_RAW, WET_RAW, 0, 100);   // dry sensor reads high
  return constrain((int)p, 0, 100);
}

bool sendNtfy(const String& title, const String& message, const char* priority, const char* tags) {
  if (WiFi.status() != WL_CONNECTED) return false;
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

void draw(int percent) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Soil moisture");
  display.setTextSize(3);
  display.setCursor(0, 14);
  display.print(percent);
  display.print("%");
  display.setTextSize(1);
  display.setCursor(0, 42);
  display.print(needsWater ? "NEEDS WATER" : "Happy");
  display.drawRect(0, 54, 124, 9, SSD1306_WHITE);
  display.fillRect(2, 56, map(percent, 0, 100, 0, 120), 5, SSD1306_WHITE);
  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  if (millis() - lastRead < 2000) return;
  lastRead = millis();

  if (WiFi.status() != WL_CONNECTED) WiFi.reconnect();

  int raw = readRaw();
  int percent = toPercent(raw);

  if (CALIBRATE) {
    Serial.print("Raw reading: ");
    Serial.println(raw);
  }

  if (!needsWater && percent < DRY_BELOW_PERCENT) {
    needsWater = true;
    if (lastAlert == 0 || millis() - lastAlert >= MIN_ALERT_GAP_MS) {
      if (sendNtfy("Plant needs water", "Soil moisture is " + String(percent) + " percent.", "default", "potted_plant")) {
        lastAlert = millis();
      }
    }
  } else if (needsWater && percent > HAPPY_ABOVE_PERCENT) {
    needsWater = false;
    sendNtfy("Plant is happy", "Soil moisture is " + String(percent) + " percent.", "low", "white_check_mark");
  }

  digitalWrite(LED_PIN, needsWater ? HIGH : LOW);
  draw(percent);
}
