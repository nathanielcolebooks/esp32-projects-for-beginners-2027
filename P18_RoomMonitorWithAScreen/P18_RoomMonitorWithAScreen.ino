#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BME280.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
Adafruit_BME280 bme;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }
  if (!bme.begin(0x76) && !bme.begin(0x77)) {
    Serial.println("BME280 not found.");
    while (true) delay(1000);
  }
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  float tempC = bme.readTemperature();
  float humidity = bme.readHumidity();
  float pressure = bme.readPressure() / 100.0;     // pascals to hectopascals

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Room monitor");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print(tempC, 1);
  display.print(" C");

  display.setCursor(0, 34);
  display.print(humidity, 0);
  display.print(" %RH");

  display.setTextSize(1);
  display.setCursor(0, 56);
  display.print(pressure, 0);
  display.print(" hPa");

  display.display();
  delay(2000);
}
