#include "config.h"
#include "sensor.h"
#include "actuator.h"
#include "indicator.h"
#include "mqtt_client.h"
#include "edge_logic.h"

unsigned long lastSensorRead  = 0;
unsigned long lastMqttPublish = 0;

SensorData      sensorData;
ConditionStatus condition = CONDITION_SAFE;

void setup() {
  Serial.begin(115200);
  Serial.println("=== Bumi Jaya Warehouse IoT ===");

  indicatorInit();
  indicatorSetColor(LED_BLUE);   // booting = biru

  sensorInit();
  actuatorInit();
  mqttSetup();

  indicatorSetColor(LED_GREEN);  // siap = hijau
  Serial.println("System ready.");
}

void loop() {
  unsigned long now = millis();

  // Baca sensor setiap 5 detik
  if (now - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = now;
    if (sensorRead(&sensorData)) {
      condition = edgeEvaluate(sensorData);
      indicatorUpdate(condition);
      actuatorAutoControl(condition);
    }
  }

  // Publish MQTT setiap 10 detik
  if (now - lastMqttPublish >= PUBLISH_INTERVAL) {
    lastMqttPublish = now;
    if (mqttIsConnected()) {
      mqttPublishSensor(sensorData, condition);
      mqttPublishActuatorStatus();
    } else {
      Serial.println("[Main] Offline - data tidak dikirim.");
    }
  }

  // MQTT loop (non-blocking)
  mqttLoop();
}