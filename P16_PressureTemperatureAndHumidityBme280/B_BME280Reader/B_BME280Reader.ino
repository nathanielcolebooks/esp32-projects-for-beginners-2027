// Sketch B: the BME280 reader. Upload this second.
#include <Wire.h>
#include <Adafruit_BME280.h>

Adafruit_BME280 bme;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!bme.begin(0x76) && !bme.begin(0x77)) {      // try both common addresses
    Serial.println("BME280 not found. Run the scanner and check the wiring.");
    while (true) delay(1000);
  }
}

void loop() {
  Serial.printf("Temperature: %.1f C   Humidity: %.1f %%   Pressure: %.1f hPa\n",
                bme.readTemperature(), bme.readHumidity(), bme.readPressure() / 100.0);
  delay(2000);
}
