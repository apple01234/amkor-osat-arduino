#include "bond.h"
#include "config.h"

static uint32_t nextSampleAt = 0;

void bondSetup() {
  pinMode(PIN_BOND_KNOB, INPUT);
}

int16_t bondReadD() {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < 8; i++) sum += analogRead(PIN_BOND_KNOB);  // 0~1023
  return BOND_KNOB_MIN_D + (int16_t)((sum / 8) * (uint32_t)(BOND_KNOB_MAX_D - BOND_KNOB_MIN_D) / 1023);
}

bool bondInSpec(int16_t d) { return d >= BOND_LCL_D && d <= BOND_UCL_D; }

void bondLoop() {
  if ((int32_t)(millis() - nextSampleAt) < 0) return;
  nextSampleAt = millis() + 1000;
  // Arduino IDE의 "시리얼 플로터"를 열면 관리도처럼 선 4개가 그려진다
  int16_t d = bondReadD();
  Serial.print(F("bond:"));
  Serial.print(d / 10);
  Serial.print('.');
  Serial.print(d % 10);
  Serial.print(F(" UCL:"));
  Serial.print(BOND_UCL_D / 10);
  Serial.print(F(" TGT:"));
  Serial.print(BOND_TARGET_D / 10);
  Serial.print(F(" LCL:"));
  Serial.println(BOND_LCL_D / 10);
}
