// ③ 본딩 공정 변수: 가변저항 노브를 "본딩 온도"로 보고 관리 한계(LCL~UCL)를 감시한다.
// 온도는 0.1°C 단위 정수(2000 = 200.0°C).
#pragma once
#include <Arduino.h>

void bondSetup();
void bondLoop();         // 1초마다 온도를 시리얼 플로터용으로 찍는다 (관리도)
int16_t bondReadD();     // 지금 노브 값 → 온도(0.1°C 단위)
bool bondInSpec(int16_t d);
