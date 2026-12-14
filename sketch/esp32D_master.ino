#include <BLEDevice.h>

#define SERVICE_UUID        "6c2e8f49-9946-4076-89fd-41c4fe03bce8"
#define CHARACTERISTIC_UUID "a33b049f-c167-4267-bc23-711754154424"
#define BUTTON_PIN          18

const char* slaveMacs[2] = {
  "E4:65:B8:59:A8:26", // Slave 1 (ESP32 DevKitV1)
  "68:EE:8F:DD:EF:99"  // Slave 2 (ESP32-S3 Super Mini)
};

BLEClient* pClients[2] = { nullptr, nullptr };
BLERemoteCharacteristic* pRemoteChars[2] = { nullptr, nullptr };
bool connected[2] = { false, false };

bool ledState = false;
int lastReading = HIGH;
int stableState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long lastReconnectAttempt = 0;
const unsigned long DEBOUNCE_MS = 50;
const unsigned long RECONNECT_INTERVAL_MS = 3000;

bool connectToSlave(int index) {
  Serial.print("[MASTER] Connecting to Slave ");
  Serial.print(index + 1);
  Serial.print(" (");
  Serial.print(slaveMacs[index]);
  Serial.println(")...");

  if (pClients[index] == nullptr) {
    pClients[index] = BLEDevice::createClient();
  }

  BLEAddress targetAddr(slaveMacs[index]);
  if (!pClients[index]->connect(targetAddr)) {
    Serial.print("[MASTER] Failed to connect to Slave ");
    Serial.println(index + 1);
    return false;
  }

  BLERemoteService* pRemoteService = pClients[index]->getService(SERVICE_UUID);
  if (pRemoteService == nullptr) {
    Serial.println("[MASTER] Service UUID not found.");
    pClients[index]->disconnect();
    return false;
  }

  pRemoteChars[index] = pRemoteService->getCharacteristic(CHARACTERISTIC_UUID);
  if (pRemoteChars[index] == nullptr) {
    Serial.println("[MASTER] Characteristic UUID not found.");
    pClients[index]->disconnect();
    return false;
  }

  connected[index] = true;
  Serial.print("[MASTER] Connected to Slave ");
  Serial.println(index + 1);
  return true;
}

void sendCommandToAll(const char* cmd) {
  for (int i = 0; i < 2; i++) {
    if (connected[i] && pClients[i]->isConnected() && pRemoteChars[i] != nullptr) {
      pRemoteChars[i]->writeValue((uint8_t*)cmd, strlen(cmd), true);
      Serial.print("[MASTER] Sent '");
      Serial.print(cmd);
      Serial.print("' -> Slave ");
      Serial.println(i + 1);
    } else {
      connected[i] = false;
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  BLEDevice::init("ESP32_MASTER");
  Serial.println("[MASTER] Initialized. Attempting Slave connections...");

  for (int i = 0; i < 2; i++) {
    connectToSlave(i);
  }
}

void loop() {
  if (millis() - lastReconnectAttempt >= RECONNECT_INTERVAL_MS) {
    lastReconnectAttempt = millis();
    for (int i = 0; i < 2; i++) {
      if (!connected[i] || (pClients[i] != nullptr && !pClients[i]->isConnected())) {
        connected[i] = false;
        connectToSlave(i);
      }
    }
  }

  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
    if (reading != stableState) {
      stableState = reading;
      if (stableState == LOW) {
        ledState = !ledState;
        const char* cmd = ledState ? "ON" : "OFF";
        Serial.print("\n[MASTER] Button pressed! Broadcasting: ");
        Serial.println(cmd);
        sendCommandToAll(cmd);
      }
    }
  }

  lastReading = reading;
}
