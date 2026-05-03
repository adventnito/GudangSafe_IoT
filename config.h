#pragma once
// Pin
#define PIN_DHT22   4
#define PIN_RELAY   26
#define PIN_LED_R   25
#define PIN_LED_G   27
#define PIN_LED_B   14
#define PIN_BUZZER  33

// WiFi
#define WIFI_SSID       "Sutekno"
#define WIFI_PASSWORD   "11223344"
#define WIFI_TIMEOUT_MS 15000

// MQTT
#define MQTT_BROKER    "192.168.1.10"
#define MQTT_PORT      1883
#define MQTT_CLIENT_ID "esp32-bumijaya"
#define MQTT_USERNAME  ""
#define MQTT_PASSWORD  ""

// MQTT Topics — disesuaikan dengan Laravel
#define TOPIC_SENSOR_DATA      "gudang/sensor"
#define TOPIC_ACTUATOR_STATUS  "gudang/actuator/status"
#define TOPIC_ACTUATOR_CMD     "gudang/actuator/kipas"
#define TOPIC_THRESHOLD_SET    "gudang/threshold/set"

// Threshold default
#define TEMP_MIN_DEFAULT  15.0f
#define TEMP_MAX_DEFAULT  30.0f
#define HUM_MIN_DEFAULT   40.0f
#define HUM_MAX_DEFAULT   70.0f
#define TEMP_WARN_OFFSET  2.0f
#define HUM_WARN_OFFSET   5.0f

// Interval (ms)
#define SENSOR_INTERVAL   900
#define PUBLISH_INTERVAL  10000