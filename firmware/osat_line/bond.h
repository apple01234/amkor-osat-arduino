// ③ 본딩 공정 변수: 가변저항 노브를 "본딩 온도"로 보고 관리 한계(LCL~UCL)를 감시한다.
#pragma once
#include <Arduino.h>

void bondSetup();
void bondLoop();       // 1초마다 값을 기록해 관리도(SPC)용 데이터를 쌓는다
float bondReadC();     // 지금 노브 값 → 온도(°C)
bool bondInSpec(float c);
String bondLiveJson(); // 최근 60초 값 JSON 배열
