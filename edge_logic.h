#pragma once
#include "sensor.h"

enum ConditionStatus {
  CONDITION_SAFE     = 0,
  CONDITION_WARNING  = 1,
  CONDITION_CRITICAL = 2
};

struct Threshold {
  float tempMin, tempMax;
  float humMin,  humMax;
};

void            edgeSetThreshold(float tMin, float tMax, float hMin, float hMax);
Threshold       edgeGetThreshold();
ConditionStatus edgeEvaluate(const SensorData& data);
const char*     conditionToString(ConditionStatus c);