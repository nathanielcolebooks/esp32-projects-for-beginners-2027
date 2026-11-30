#include <WiFi.h>
#include <time.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* TIME_ZONE     = "WAT-1";          // Lagos. Change to your own.

Adafruit_SSD1306 display(128, 64, &Wire, -1);
unsigned long lastDraw = 0;

void showMessage(const char* msg) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 28);
  display.print(msg);
  display.display();
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }

  showMessage("Connecting Wi-Fi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  showMessage("Syncing time...");
  configTzTime(TIME_ZONE, "pool.ntp.org", "time.google.com");
}

void loop() {
  if (millis() - lastDraw < 1000) return;
  lastDraw = millis();

  struct tm t;
  if (!getLocalTime(&t, 100)) {               // not synced yet
    showMessage("Syncing time...");
    return;
  }

  char timeText[12];
  char dateText[24];
  strftime(timeText, sizeof(timeText), "%H:%M:%S", &t);
  strftime(dateText, sizeof(dateText), "%a %d %b %Y", &t);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(16, 14);
  display.print(timeText);
  display.setTextSize(1);
  display.setCursor(22, 44);
  display.print(dateText);
  display.display();
}
