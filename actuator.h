#pragma once
#include "edge_logic.h"

enum FanTrigger { 
  TRIGGER_MANUAL = 0, 
  TRIGGER_AUTO   = 1 
};

void actuatorInit();
void actuatorSetFan(bool on, FanTrigger trigger);
bool actuatorFanIsOn();
void actuatorAutoControl(ConditionStatus condition);