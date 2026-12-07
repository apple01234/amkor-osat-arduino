// ④ 파이널 테스트: 패키지 리드의 저항을 재서 오픈/숏/값 이탈을 판정하고 서보로 Bin 분류.
#pragma once
#include <Arduino.h>

struct TestResult {
  int16_t mv;
  uint8_t bin;         // 1=PASS, 2=값 이탈(PARAM), 3=OPEN/SHORT
  const char* reason;  // "PASS" | "PARAM" | "OPEN" | "SHORT"
};

void testerSetup();
void testerLoop();    // 분류 후 서보를 제자리로 돌린다
TestResult testerRun();
void testerSort(uint8_t bin);
void testerHome();
