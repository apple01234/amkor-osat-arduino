// OLED, 상태 LED, 부저, 리셋 버튼.
#pragma once
#include <Arduino.h>

enum class Led : uint8_t { OFF, RED, YELLOW, GREEN };

void ioSetup();
void ioLoop();  // 부저 끄기 등 시간 처리. loop()에서 매번 호출
void ioLed(Led led);
void ioBeep(uint16_t ms);
// 큰 글씨 1줄 + 작은 글씨 2줄 메시지를 ms 동안 표시. 그동안은 기본 화면을 덮는다.
// 같은 내용을 시리얼 모니터에도 찍는다.
void ioMessage(const char* big, const char* line2, const char* line3 = "", uint16_t ms = 3000);
// 기본 화면(메시지가 없을 때). 내용이 바뀔 때만 다시 그린다.
void ioHome(const char* title, const char* big, const char* sub);
bool ioButtonPressed();  // 눌린 순간 한 번만 true

// 0.1°C 단위 정수 → "228.0" 같은 글자 (buf는 8칸 이상)
char* ioDeci(int16_t d, char* buf);
