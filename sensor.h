#pragma once
#include <Arduino.h>

struct SensorData {
  float    temperature;
  float    humidity;
  uint32_t timestamp;
  bool     valid;
};

void sensorInit();
bool sensorRead(SensorData* out);