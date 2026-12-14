#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

#define SERVICE_UUID        "6c2e8f49-9946-4076-89fd-41c4fe03bce8"
#define CHARACTERISTIC_UUID "a33b049f-c167-4267-bc23-711754154424"
#define LED_PIN             13

class CommandCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) override {
    String rxValue = pCharacteristic->getValue().c_str();
    rxValue.trim();

    if (rxValue.length() > 0) {
      Serial.print("[SLAVE_2] Received: ");
      Serial.println(rxValue);

      if (rxValue == "ON") {
        digitalWrite(LED_PIN, HIGH);
        Serial.println("[SLAVE_2] LED -> ON");
      } else if (rxValue == "OFF") {
        digitalWrite(LED_PIN, LOW);
        Serial.println("[SLAVE_2] LED -> OFF");
      }
    }
  }
};

class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override {
    Serial.println("[SLAVE_2] Master connected.");
  }
  void onDisconnect(BLEServer* pServer) override {
    Serial.println("[SLAVE_2] Master disconnected. Restarting advertising...");
    BLEDevice::startAdvertising();
  }
};

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  BLEDevice::init("ESP32_SLAVE_2");
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new ServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);
  BLECharacteristic *pCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
  );
  pCharacteristic->setCallbacks(new CommandCallbacks());
  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  BLEDevice::startAdvertising();
  Serial.println("[SLAVE_2] Advertising and waiting for Master...");
}

void loop() {
}
