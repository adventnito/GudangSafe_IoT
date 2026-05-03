#include "edge_logic.h"
#include "config.h"

static Threshold g_threshold = {
  TEMP_MIN_DEFAULT, TEMP_MAX_DEFAULT,
  HUM_MIN_DEFAULT,  HUM_MAX_DEFAULT
};

void edgeSetThreshold(float tMin, float tMax, float hMin, float hMax) {
  g_threshold = { tMin, tMax, hMin, hMax };
  Serial.printf("[Edge] Threshold diperbarui: T %.1f-%.1f C | H %.1f-%.1f%%\n",
    tMin, tMax, hMin, hMax);
}

Threshold edgeGetThreshold() { return g_threshold; }

ConditionStatus edgeEvaluate(const SensorData& d) {
  if (!d.valid) return CONDITION_SAFE;

  bool tempCritical = d.temperature < g_threshold.tempMin || 
                      d.temperature > g_threshold.tempMax;
  bool humCritical  = d.humidity    < g_threshold.humMin  || 
                      d.humidity    > g_threshold.humMax;
  if (tempCritical || humCritical) return CONDITION_CRITICAL;

  bool tempWarn = d.temperature < g_threshold.tempMin + TEMP_WARN_OFFSET ||
                  d.temperature > g_threshold.tempMax - TEMP_WARN_OFFSET;
  bool humWarn  = d.humidity    < g_threshold.humMin  + HUM_WARN_OFFSET  ||
                  d.humidity    > g_threshold.humMax   - HUM_WARN_OFFSET;
  if (tempWarn || humWarn) return CONDITION_WARNING;

  return CONDITION_SAFE;
}

const char* conditionToString(ConditionStatus c) {
  switch (c) {
    case CONDITION_WARNING:  return "warning";
    case CONDITION_CRITICAL: return "critical";
    default:                 return "safe";
  }
}