// 핀 배정과 판정 기준을 한곳에 모은 설정 파일입니다.
// 실제 보드의 핀맵을 보고 바꿀 일이 생기면 이 파일만 고치세요.
#pragma once
#include <Arduino.h>

// ---------- 핀 (Arduino Uno 기준) ----------
// D0/D1은 시리얼(USB)용이라 비워 둔다.
// SPI는 우노 고정 핀: MOSI 11, MISO 12, SCK 13 (RC522 3개가 공유)
// I2C(OLED)도 고정 핀: SDA A4, SCL A5
constexpr uint8_t PIN_BUTTON     = 2;   // 시연 리셋 버튼 (GND로 연결, 내부 풀업)
constexpr uint8_t PIN_SERVO      = 3;
constexpr uint8_t PIN_BUZZER     = 4;   // 능동(액티브) 부저
constexpr uint8_t PIN_LED_RED    = 5;
constexpr uint8_t PIN_NEOPIXEL   = 6;
constexpr uint8_t PIN_RFID_RST   = 9;   // RC522 3개가 공유
constexpr uint8_t PIN_RFID_SS[3] = {10, 8, 7};  // 리더별 SS (아래 READER_* 순서)
constexpr uint8_t PIN_BOND_KNOB  = A0;
constexpr uint8_t PIN_TEST_ADC   = A1;
constexpr uint8_t PIN_LED_YEL    = A2;  // 아날로그 핀을 디지털 출력으로 사용
constexpr uint8_t PIN_LED_GRN    = A3;

// RC522 리더 번호
constexpr uint8_t READER_BOND  = 0;  // ③ 본딩 스테이션
constexpr uint8_t READER_TEST  = 1;  // ④ 파이널 테스트 스테이션
constexpr uint8_t READER_QUERY = 2;  // ⑤ 이력 조회 (면접관이 찍어 보는 곳, 결과는 OLED)

// ---------- ① 웨이퍼 맵 ----------
constexpr bool MATRIX_SERPENTINE    = false;  // 매트릭스 배선이 지그재그면 true
constexpr uint8_t MATRIX_BRIGHTNESS = 40;     // 0~255. 전류 때문에 낮게 유지
constexpr uint8_t WAFER_DEFECT_PERCENT = 10;  // 불량 다이 비율(%)
constexpr uint16_t WAFER_PROBE_STEP_MS = 60;  // 다이 하나 검사하는 연출 시간

// ---------- ③ 본딩 공정 변수 (모의 온도, 0.1°C 단위 정수) ----------
// 우노는 메모리가 작아 소수(float) 대신 0.1°C 단위 정수로 다룬다. 2000 = 200.0°C
constexpr int16_t BOND_KNOB_MIN_D = 1500;  // 노브를 끝까지 돌렸을 때 150.0°C
constexpr int16_t BOND_KNOB_MAX_D = 2500;  // 250.0°C
constexpr int16_t BOND_TARGET_D   = 2000;  // 200.0°C
constexpr int16_t BOND_LCL_D      = 1850;  // 관리 하한 185.0°C
constexpr int16_t BOND_UCL_D      = 2150;  // 관리 상한 215.0°C

// ---------- ④ 오픈/숏 테스트 (측정 전압, mV) ----------
// 회로: 5V - 기준저항 10k - [A1] - 패키지 - GND
// 양품 10kΩ(또는 3.3kΩ x3) ≈ 2500mV, 숏 ≈ 0mV, 오픈 ≈ 5000mV
// 칩렛 1개 숏(3.3kΩ x2) ≈ 1990mV → 값 이탈(BIN 2)
// 저항 오차(±5%)가 있으니 실제로 재 보고 조정하세요.
constexpr int16_t TEST_SHORT_MV   = 300;   // 이하면 SHORT
constexpr int16_t TEST_OPEN_MV    = 4500;  // 이상이면 OPEN
constexpr int16_t TEST_PASS_LO_MV = 2250;  // PASS 구간
constexpr int16_t TEST_PASS_HI_MV = 2750;

// ---------- ④ Bin 분류 서보 각도 ----------
constexpr uint8_t SERVO_HOME = 90;
constexpr uint8_t SERVO_BIN_ANGLE[4] = {90, 30, 90, 150};  // [0]=미사용, BIN1, BIN2, BIN3
constexpr uint16_t SERVO_RETURN_MS = 1500;
