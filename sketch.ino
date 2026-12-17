
#include <WiFi.h>
#include <PubSubClient.h>

// WiFi settings
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT settings
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic = "ece/esp32/sensor/readings";

WiFiClient espClient;
PubSubClient mqtt(espClient);

// Sensor
const int sensorPin = 34;

// Timing
unsigned long lastRead = 0;
unsigned long lastWiFiAttempt = 0;
unsigned long lastMQTTAttempt = 0;

const unsigned long readInterval = 2000;
const unsigned long reconnectInterval = 5000;

// Offline buffer
struct Reading {
  int value;
  unsigned long time;
};

Reading buffer[20];
int head = 0, tail = 0, count = 0;

bool simulateOffline = false;

// Add reading to buffer
void addToBuffer(int value) {
  if (count == 20) {
    head = (head + 1) % 20;
    count--;
    Serial.println("Buffer full: oldest reading removed");
  }

  buffer[tail].value = value;
  buffer[tail].time = millis();

  tail = (tail + 1) % 20;
  count++;

  Serial.print("Stored offline. Buffer size: ");
  Serial.println(count);
}

// Publish a reading
bool publishReading(Reading r) {
  char payload[100];

  snprintf(payload, sizeof(payload),
    "{\"value\":%d,\"uptime_ms\":%lu}",
    r.value, r.time);

  return mqtt.publish(topic, payload);
}

// Connect to WiFi without blocking
void reconnectWiFi() {
  if (WiFi.status() == WL_CONNECTED ||
      simulateOffline) return;

  if (millis() - lastWiFiAttempt >= reconnectInterval) {
    lastWiFiAttempt = millis();

    Serial.println("Connecting to WiFi...");
    WiFi.begin(ssid, password);
  }
}

// Connect to MQTT
void reconnectMQTT() {
  if (WiFi.status() != WL_CONNECTED ||
      !mqtt.connected() || simulateOffline) {

    if (WiFi.status() == WL_CONNECTED &&
        !mqtt.connected() &&
        !simulateOffline &&
        millis() - lastMQTTAttempt >= reconnectInterval) {

      lastMQTTAttempt = millis();

      Serial.println("Connecting to MQTT...");

      if (mqtt.connect("ESP32_Sensor_Client")) {
        Serial.println("MQTT connected!");
      }
    }
  }
}

// Send stored readings
void flushBuffer() {
  if (!mqtt.connected() || count == 0) return;

  if (publishReading(buffer[head])) {
    Serial.println("Offline reading delivered!");

    head = (head + 1) % 20;
    count--;
  }
}

void setup() {
  Serial.begin(115200);

  mqtt.setServer(mqtt_server, mqtt_port);

  WiFi.begin(ssid, password);

  Serial.println("ESP32 IoT Monitoring Started");
  Serial.println("Type 'o' to simulate offline.");
  Serial.println("Type 'r' to reconnect.");
}

void loop() {
  // Serial commands for testing
  if (Serial.available()) {
    char cmd = Serial.read();

    if (cmd == 'o') {
      simulateOffline = true;
      WiFi.disconnect();
      mqtt.disconnect();
      Serial.println("Network OFFLINE");
    }

    if (cmd == 'r') {
      simulateOffline = false;
      lastWiFiAttempt = 0;
      lastMQTTAttempt = 0;
      Serial.println("Reconnecting...");
    }
  }

  // Network management
  reconnectWiFi();

  if (WiFi.status() == WL_CONNECTED) {
    reconnectMQTT();
    mqtt.loop();
  }

  // Read sensor every 2 seconds
  if (millis() - lastRead >= readInterval) {
    lastRead = millis();

    int sensorValue = analogRead(sensorPin);

    Serial.print("Sensor value: ");
    Serial.println(sensorValue);

    Reading newReading = {sensorValue, millis()};

    if (mqtt.connected() && count == 0) {
      if (publishReading(newReading)) {
        Serial.println("Reading published!");
      } else {
        addToBuffer(sensorValue);
      }
    } else {
      addToBuffer(sensorValue);
    }
  }

  // Deliver buffered data after reconnection
  flushBuffer();
}
