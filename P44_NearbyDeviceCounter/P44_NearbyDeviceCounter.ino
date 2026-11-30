#include <BLEDevice.h>
#include <BLEScan.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int SCAN_SECONDS = 5;

Adafruit_SSD1306 display(128, 64, &Wire, -1);
BLEScan* scan;
int highest = 0;

void show(int count) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Nearby Bluetooth");
  display.setTextSize(3);
  display.setCursor(0, 16);
  display.print(count);
  display.setTextSize(1);
  display.setCursor(0, 50);
  display.print("Highest: ");
  display.print(highest);
  display.display();
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }

  BLEDevice::init("");
  scan = BLEDevice::getScan();
  scan->setActiveScan(true);       // asks devices for extra information
  scan->setInterval(100);
  scan->setWindow(99);
}

void loop() {
  BLEScanResults* found = scan->start(SCAN_SECONDS, false);   // blocks for 5 seconds
  int count = found->getCount();
  scan->clearResults();                                       // free the memory

  if (count > highest) highest = count;
  Serial.print("Devices: ");
  Serial.println(count);
  show(count);
}
