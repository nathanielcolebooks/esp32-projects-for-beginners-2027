#include <WiFi.h>
#include <time.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* TIME_ZONE     = "WAT-1";

const char* TARGET_NAME = "New Year";
const int TARGET_YEAR  = 2027;
const int TARGET_MONTH = 1;      // 1 to 12
const int TARGET_DAY   = 1;

Adafruit_SSD1306 display(128, 64, &Wire, -1);
unsigned long lastDraw = 0;
time_t targetTime = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  configTzTime(TIME_ZONE, "pool.ntp.org", "time.google.com");
  struct tm now;
  while (!getLocalTime(&now, 1000)) { }          // wait until synced

  struct tm target = {};                         // all fields start at zero
  target.tm_year = TARGET_YEAR - 1900;           // years since 1900
  target.tm_mon  = TARGET_MONTH - 1;             // months start at 0
  target.tm_mday = TARGET_DAY;
  target.tm_isdst = -1;                          // let the system decide
  targetTime = mktime(&target);                  // midnight, local time
}

void loop() {
  if (millis() - lastDraw < 1000) return;
  lastDraw = millis();

  long left = (long)difftime(targetTime, time(nullptr));

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Until ");
  display.print(TARGET_NAME);

  if (left <= 0) {
    display.setTextSize(2);
    display.setCursor(10, 30);
    display.print("It is here!");
  } else {
    long days  = left / 86400L;
    long hours = (left % 86400L) / 3600L;
    long mins  = (left % 3600L) / 60L;
    long secs  = left % 60L;

    display.setTextSize(3);
    display.setCursor(0, 14);
    display.print(days);
    display.setTextSize(1);
    display.print(days == 1 ? " day" : " days");

    char line[16];
    snprintf(line, sizeof(line), "%02ld:%02ld:%02ld", hours, mins, secs);
    display.setTextSize(2);
    display.setCursor(16, 46);
    display.print(line);
  }
  display.display();
}
