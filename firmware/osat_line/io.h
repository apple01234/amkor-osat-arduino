// OLED, 상태 LED, 부저, 리셋 버튼.
#pragma once
#include <Arduino.h>

enum class Led : uint8_t { OFF, RED, YELLOW, GREEN };

void ioSetup();
void ioLoop();  // 부저 끄기 등 시간 처리. loop()에서 매번 호출
void ioLed(Led led);
void ioBeep(uint16_t ms);
// 큰 글씨 2줄 메시지를 ms 동안 표시. 그동안은 기본 화면을 덮는다.
void ioMessage(const String& line1, const String& line2, uint16_t ms = 3000);
// 기본 화면(메시지가 없을 때)
void ioHome(const String& title, const String& big, const String& sub);
bool ioButtonPressed();  // 눌린 순간 한 번만 true
