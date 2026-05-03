#pragma once
#include "edge_logic.h"

#define LED_OFF    0x000000
#define LED_GREEN  0x00FF00
#define LED_YELLOW 0xFFFF00
#define LED_RED    0xFF0000
#define LED_BLUE   0x0000FF

void indicatorInit();
void indicatorSetColor(uint32_t rgb);
void indicatorUpdate(ConditionStatus condition);
void indicatorBuzzerBeep(int times, int durationMs);