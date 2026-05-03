#include "actuator.h"
#include "config.h"
#include <Arduino.h>

static bool g_fanOn = false;

void actuatorInit() {
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, LOW);
  g_fanOn = false;
  Serial.println("[Actuator] Relay initialized. Fan OFF.");
}

void actuatorSetFan(bool on, FanTrigger trigger) {
  if (g_fanOn == on) return;
  g_fanOn = on;
  digitalWrite(PIN_RELAY, on ? HIGH : LOW);
  Serial.printf("[Actuator] Fan %s (%s)\n",
    on ? "ON" : "OFF",
    trigger == TRIGGER_AUTO ? "AUTO" : "MANUAL");
}

bool actuatorFanIsOn() { return g_fanOn; }

void actuatorAutoControl(ConditionStatus condition) {
  if (condition == CONDITION_CRITICAL || condition == CONDITION_WARNING) {
    actuatorSetFan(true, TRIGGER_AUTO);
  } else {
    actuatorSetFan(false, TRIGGER_AUTO);
  }
}