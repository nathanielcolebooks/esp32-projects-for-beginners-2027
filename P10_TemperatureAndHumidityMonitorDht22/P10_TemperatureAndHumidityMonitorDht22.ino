#include <DHT.h>

const int DHT_PIN = 16;
DHT dht(DHT_PIN, DHT22);

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  delay(2000);                          // the DHT22 needs 2 s between readings
  float humidity = dht.readHumidity();
  float tempC = dht.readTemperature();

  if (isnan(humidity) || isnan(tempC)) {      // "not a number" means a failed read
    Serial.println("Could not read the sensor. Check the wiring.");
    return;
  }
  Serial.printf("Temperature: %.1f C   Humidity: %.1f %%\n", tempC, humidity);
}
