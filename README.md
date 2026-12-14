# # Laboratory Activity 7: ESP32 Bluetooth Low Energy (BLE) Master–Slave System

## Objective
Configure one ESP32 board as a **BLE Master (Client)** and two ESP32 boards as **BLE Slaves (Servers)** to broadcast real-time `"ON"` and `"OFF"` LED control commands over Bluetooth Low Energy using a debounced push button.

---

## Group Members & Assigned Roles
> *Formation guidelines: 1 Master and 2 Slaves.*

| Member | Assigned Role | Board Model | BLE MAC Address | GPIO Assignment |
| :--- | :--- | :--- | :--- | :--- |
| **[Justine]** | **Master (BLE Client)** | ESP32D | — | `GPIO 18` (Push Button → `GND`, `INPUT_PULLUP`) |
| **[Kyle]** | **Slave 1 (BLE Server)** | ESP32 DevKitV1 | `E4:65:B8:59:A8:26` | `GPIO 2` (LED + `220Ω` Resistor → `GND`) |
| **[Soco]** | **Slave 2 (BLE Server)** | ESP32-S3 Super Mini | `68:EE:8F:DD:EF:99` | `GPIO 13` (LED + `220Ω` Resistor → `GND`) |

---

## BLE Configuration & UUIDs
All three devices communicate using custom-generated 128-bit UUIDs:
* **Service UUID:** `6c2e8f49-9946-4076-89fd-41c4fe03bce8`
* **Characteristic UUID:** `a33b049f-c167-4267-bc23-711754154424` (`PROPERTY_READ | PROPERTY_WRITE`)

---

## Hardware Wiring Summary
1. **Master (`ESP32D`):**
   * Push Button Terminal A → `GPIO 18`
   * Push Button Terminal B → `GND`
2. **Slave 1 (`ESP32 DevKitV1`):**
   * `GPIO 2` → `220Ω` Resistor → LED Anode (`+`) → LED Cathode (`-`) → `GND`
3. **Slave 2 (`ESP32-S3 Super Mini`):**
   * `GPIO 13` → `220Ω` Resistor → LED Anode (`+`) → LED Cathode (`-`) → `GND`

---

## Repository Structure
* `master/master.ino` — BLE Client firmware with non-blocking `millis()` button debounce (`50 ms`) and automatic reconnection (`3000 ms`).
* `slave1/slave1.ino` — BLE Server firmware advertising as `ESP32_SLAVE_1` and controlling `GPIO 2`.
* `slave2/slave2.ino` — BLE Server firmware advertising as `ESP32_SLAVE_2` and controlling `GPIO 13`.

---
