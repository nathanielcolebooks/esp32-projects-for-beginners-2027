#include <WiFi.h>
#include <time.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

struct City {
  const char* code;      // three letters so it fits at text size 2
  const char* zone;      // POSIX time-zone string
};

const City CITIES[] = {
  {"LOS", "WAT-1"},
  {"LON", "GMT0BST,M3.5.0/1,M10.5.0"},
  {"NYC", "EST5EDT,M3.2.0,M11.1.0"},
  {"TYO", "JST-9"}
};
const int CITY_COUNT = sizeof(CITIES) / sizeof(CITIES[0]);

Adafruit_SSD1306 display(128, 64, &Wire, -1);
unsigned long lastDraw = 0;

// Time in a given zone, as text like "14:05".
void timeIn(const char* zone, char* out, size_t size) {
  setenv("TZ", zone, 1);
  tzset();
  time_t now = time(nullptr);
  struct tm t;
  localtime_r(&now, &t);
  strftime(out, size, "%H:%M", &t);
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 28);
  display.print("Syncing time...");
  display.display();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  configTime(0, 0, "pool.ntp.org", "time.google.com");   // plain UTC
  while (time(nullptr) < 1700000000) delay(200);          // wait for a real date
}

void loop() {
  if (millis() - lastDraw < 1000) return;
  lastDraw = millis();

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  for (int i = 0; i < CITY_COUNT; i++) {
    char buf[8];
    timeIn(CITIES[i].zone, buf, sizeof(buf));
    display.setCursor(6, i * 16);
    display.print(CITIES[i].code);
    display.print(" ");
    display.print(buf);
  }
  display.display();
}
