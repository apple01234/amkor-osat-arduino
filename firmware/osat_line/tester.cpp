#include "tester.h"
#include <Servo.h>
#include "config.h"

static Servo sorter;
static uint32_t returnAt = 0;
static bool returning = false;

void testerSetup() {
  pinMode(PIN_TEST_ADC, INPUT);
  sorter.attach(PIN_SERVO, 500, 2400);  // SG90
  sorter.write(SERVO_HOME);
}

TestResult testerRun() {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < 16; i++) sum += analogRead(PIN_TEST_ADC);  // 0~1023 (5V 기준)
  int16_t mv = (int16_t)((sum / 16) * 5000UL / 1023);

  if (mv <= TEST_SHORT_MV) return {mv, 3, "SHORT"};
  if (mv >= TEST_OPEN_MV) return {mv, 3, "OPEN"};
  if (mv >= TEST_PASS_LO_MV && mv <= TEST_PASS_HI_MV) return {mv, 1, "PASS"};
  return {mv, 2, "PARAM"};
}

void testerSort(uint8_t bin) {
  if (bin < 1 || bin > 3) return;
  sorter.write(SERVO_BIN_ANGLE[bin]);
  returnAt = millis() + SERVO_RETURN_MS;
  returning = true;
}

void testerHome() {
  sorter.write(SERVO_HOME);
  returning = false;
}

void testerLoop() {
  if (returning && (int32_t)(millis() - returnAt) >= 0) testerHome();
}
