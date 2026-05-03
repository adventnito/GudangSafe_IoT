#include "mqtt_client.h"
#include "config.h"
#include "actuator.h"
#include "edge_logic.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

static WiFiClient   wifiClient;
static PubSubClient mqttClient(wifiClient);

static void connectWiFi();
static void connectMQTT();
static void onMessage(char* topic, byte* payload, unsigned int len);

void mqttSetup() {
  connectWiFi();
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setCallback(onMessage);
  mqttClient.setBufferSize(512);
  connectMQTT();
}

void mqttLoop() {
  if (!mqttClient.connected()) {
    static unsigned long lastRetry = 0;
    if (millis() - lastRetry > 5000) {
      lastRetry = millis();
      if (WiFi.status() != WL_CONNECTED) connectWiFi();
      if (WiFi.status() == WL_CONNECTED)  connectMQTT();
    }
  }
  mqttClient.loop();
}

bool mqttIsConnected() { return mqttClient.connected(); }

void mqttPublishSensor(const SensorData& data, ConditionStatus condition) {
  if (!data.valid) return;
  StaticJsonDocument<256> doc;
  doc["device_id"]   = MQTT_CLIENT_ID;
  doc["temperature"] = data.temperature;
  doc["humidity"]    = data.humidity;
  doc["condition"]   = conditionToString(condition);
  doc["timestamp"]   = data.timestamp;
  char buf[256];
  serializeJson(doc, buf);
  mqttClient.publish(TOPIC_SENSOR_DATA, buf, true);
  Serial.println("[MQTT] Sensor data published.");
}

void mqttPublishActuatorStatus() {
  StaticJsonDocument<128> doc;
  doc["device_id"] = MQTT_CLIENT_ID;
  doc["fan"]       = actuatorFanIsOn() ? "on" : "off";
  char buf[128];
  serializeJson(doc, buf);
  mqttClient.publish(TOPIC_ACTUATOR_STATUS, buf, true);
}

static void onMessage(char* topic, byte* payload, unsigned int len) {
  char msg[256] = {0};
  if (len >= sizeof(msg)) len = sizeof(msg) - 1;
  memcpy(msg, payload, len);
  Serial.printf("[MQTT] Pesan masuk [%s]: %s\n", topic, msg);

  StaticJsonDocument<256> doc;
  if (deserializeJson(doc, msg)) return;

  if (strcmp(topic, TOPIC_ACTUATOR_CMD) == 0) {
    const char* cmd = doc["command"];
    if (cmd) actuatorSetFan(strcmp(cmd, "on") == 0, TRIGGER_MANUAL);
  }
  else if (strcmp(topic, TOPIC_THRESHOLD_SET) == 0) {
    edgeSetThreshold(
      doc["temp_min"] | TEMP_MIN_DEFAULT,
      doc["temp_max"] | TEMP_MAX_DEFAULT,
      doc["hum_min"]  | HUM_MIN_DEFAULT,
      doc["hum_max"]  | HUM_MAX_DEFAULT
    );
  }
}

static void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.printf("[WiFi] Connecting to %s", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_TIMEOUT_MS) {
    delay(500); Serial.print('.');
  }
  if (WiFi.status() == WL_CONNECTED)
    Serial.printf("\n[WiFi] Connected. IP: %s\n", WiFi.localIP().toString().c_str());
  else
    Serial.println("\n[WiFi] GAGAL - mode offline.");
}

static void connectMQTT() {
  if (mqttClient.connected()) return;
  Serial.printf("[MQTT] Connecting to %s... ", MQTT_BROKER);
  if (mqttClient.connect(MQTT_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD)) {
    Serial.println("OK");
    mqttClient.subscribe(TOPIC_ACTUATOR_CMD);
    mqttClient.subscribe(TOPIC_THRESHOLD_SET);
  } else {
    Serial.printf("GAGAL (rc=%d)\n", mqttClient.state());
  }
}