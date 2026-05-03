#include "indicator.h"
#include "config.h"
#include <Arduino.h>

void indicatorInit() {
  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_LED_G, OUTPUT);
  pinMode(PIN_LED_B, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  indicatorSetColor(LED_OFF);
  digitalWrite(PIN_BUZZER, LOW);
  Serial.println("[Indicator] LED RGB & Buzzer initialized.");
}

void indicatorSetColor(uint32_t rgb) {
  analogWrite(PIN_LED_R, (rgb >> 16) & 0xFF);
  analogWrite(PIN_LED_G, (rgb >> 8)  & 0xFF);
  analogWrite(PIN_LED_B,  rgb        & 0xFF);
}

void indicatorBuzzerBeep(int times, int durationMs) {
  for (int i = 0; i < times; i++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(durationMs);
    digitalWrite(PIN_BUZZER, LOW);
    if (i < times - 1) delay(100);
  }
}

void indicatorUpdate(ConditionStatus condition) {
  switch (condition) {
    case CONDITION_SAFE:
      indicatorSetColor(LED_GREEN);
      break;
    case CONDITION_WARNING:
      indicatorSetColor(LED_YELLOW);
      indicatorBuzzerBeep(1, 200);
      break;
    case CONDITION_CRITICAL:
      indicatorSetColor(LED_RED);
      indicatorBuzzerBeep(3, 300);
      break;
  }
}