#include "sensor.h"
#include "config.h"
#include <DHT.h>

static DHT dht(PIN_DHT22, DHT11);

void sensorInit() {
  pinMode(PIN_DHT22, INPUT_PULLUP);
  dht.begin();
  Serial.println("[Sensor] DHT22 initialized.");
}

bool sensorRead(SensorData* out) {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("[Sensor] ERROR: Gagal baca DHT22!");
    out->valid = false;
    return false;
  }

  out->temperature = t;
  out->humidity    = h;
  out->timestamp   = millis();
  out->valid       = true;

  Serial.printf("[Sensor] Suhu: %.1f C  Kelembaban: %.1f%%\n", t, h);
  return true;
}