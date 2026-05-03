#pragma once
#include "sensor.h"
#include "edge_logic.h"

void mqttSetup();
void mqttLoop();
bool mqttIsConnected();
void mqttPublishSensor(const SensorData& data, ConditionStatus condition);
void mqttPublishActuatorStatus();