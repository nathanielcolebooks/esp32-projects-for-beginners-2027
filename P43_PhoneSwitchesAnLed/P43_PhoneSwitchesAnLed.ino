#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

const int LED_PIN = 4;

class SwitchCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* characteristic) {
    String value = characteristic->getValue();
    if (value.length() == 0) return;

    char first = value[0];
    if (first == '1' || first == 1) {          // text "1" or the byte 1
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED on");
    } else if (first == '0' || first == 0) {   // text "0" or the byte 0
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED off");
    } else {
      Serial.println("Ignored an unknown value");
    }
  }
};

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  BLEDevice::init("ESP32-Switch");
  BLEServer* server = BLEDevice::createServer();
  server->advertiseOnDisconnect(true);

  BLEService* service = server->createService(SERVICE_UUID);
  BLECharacteristic* characteristic = service->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);
  characteristic->setCallbacks(new SwitchCallbacks());
  characteristic->setValue("0");
  service->start();

  BLEAdvertising* advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE_UUID);
  advertising->setScanResponse(true);
  BLEDevice::startAdvertising();
  Serial.println("BLE ready");
}

void loop() {
  delay(1000);
}
