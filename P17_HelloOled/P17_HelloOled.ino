#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 64;
const uint8_t OLED_ADDRESS = 0x3C;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED not found. Run the I2C scanner from Project 16.");
    while (true) delay(1000);               // stop here
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 0);
  display.println("Hello!");

  display.setTextSize(1);
  display.println();
  display.println("ESP32 + OLED");
  display.println("I2C address 0x3C");

  display.drawRect(0, 50, 128, 14, SSD1306_WHITE);   // x, y, width, height
  display.setCursor(6, 54);
  display.print("Made by you");

  display.display();                         // show everything we drew
}

void loop() {
}
