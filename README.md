# ESP32-MQTT-Offline-Buffering
ESP32-based IoT sensor monitoring using MQTT, WiFi reconnection and offline data buffering.
# ESP32 MQTT Sensor Monitoring with Offline Buffering

## 1. Project Overview

This project uses an ESP32 microcontroller to collect sensor readings and publish them to an MQTT broker using WiFi.

When the network connection is unavailable, the ESP32 temporarily stores sensor readings in an offline buffer. Once the network reconnects, the stored readings are automatically published to the MQTT broker.

## 2. Objectives

- Connect ESP32 to WiFi.
- Collect sensor readings.
- Publish sensor data using MQTT.
- Detect network disconnection.
- Store readings while offline.
- Reconnect automatically and send buffered readings.

## 3. Components Required

- ESP32 DevKit V1
- Potentiometer (simulated sensor)
- Wokwi Simulator
- MQTT Broker (HiveMQ)
- PubSubClient Library

## 4. Circuit Connections

| Potentiometer | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| Signal | GPIO 34 |

## 5. Technologies Used

- Arduino C++
- ESP32
- WiFi
- MQTT Protocol
- HiveMQ Public Broker
- Wokwi Simulator
- GitHub

## 6. Working Principle

1. ESP32 reads sensor values every 2 seconds.
2. Sensor readings are published to the MQTT broker through WiFi.
3. If WiFi disconnects, the ESP32 continues collecting readings.
4. The readings are stored in a temporary offline buffer.
5. ESP32 attempts to reconnect to WiFi and MQTT.
6. After reconnection, buffered readings are automatically published.

## 7. MQTT Configuration

- Broker: broker.hivemq.com
- Port: 1883
- Topic: ece/esp32/sensor/readings
- Protocol: MQTT

## 8. Testing

### Test 1: Normal Operation
Sensor readings are collected and published to the MQTT broker.

### Test 2: Offline Operation
Type `o` in the Serial Monitor to simulate network disconnection.

Sensor readings are stored in the offline buffer.

### Test 3: Reconnection
Type `r` in the Serial Monitor to reconnect.

The stored readings are automatically delivered after MQTT reconnection.

## 9. Expected Output

Example MQTT message:

```json
{
  "value": 2033,
  "uptime_ms": 6000
}
```

## 10. Conclusion

This project demonstrates reliable IoT communication using ESP32, WiFi and MQTT. It handles network failures through offline data buffering and automatic reconnection, ensuring that collected sensor readings can be delivered after connectivity is restored.

## 11. Project Simulation

Wokwi Link: Add your saved Wokwi project link here.

## 12. Evidence

Screenshots of the following tests are included in the screenshots folder:

- Normal MQTT operation
- Offline data buffering
- Network reconnection
- MQTT messages received in HiveMQ
