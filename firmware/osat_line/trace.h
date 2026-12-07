// ⑤ 이력 추적: RC522 리더 3개(본딩/테스트/조회)를 돌아가며 확인한다.
#pragma once
#include <Arduino.h>

using ScanHandler = void (*)(uint8_t reader, const char* uid);

void traceSetup();
void traceLoop(ScanHandler onScan);
