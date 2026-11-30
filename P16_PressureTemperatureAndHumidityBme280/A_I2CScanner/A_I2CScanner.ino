// Sketch A: I2C scanner. Upload this first.
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin();                          // SDA = 21, SCL = 22 on the ESP32
  delay(1000);
  Serial.println("Scanning...");
  int found = 0;
  for (byte address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {   // 0 means a device answered
      Serial.printf("Found device at 0x%02X\n", address);
      found++;
    }
  }
  if (found == 0) Serial.println("No devices found. Check the wiring.");
}

void loop() {
}
