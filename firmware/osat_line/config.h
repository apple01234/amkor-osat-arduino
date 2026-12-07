// 핀 배정과 판정 기준을 한곳에 모은 설정 파일입니다.
// 실제 보드의 핀맵을 보고 바꿀 일이 생기면 이 파일만 고치세요.
#pragma once
#include <Arduino.h>

// ---------- 핀 (ESP32 DevKit V1 30핀 기준) ----------
constexpr int PIN_NEOPIXEL   = 4;
constexpr int PIN_SDA        = 21;  // OLED
constexpr int PIN_SCL        = 22;  // OLED
constexpr int PIN_RFID_RST   = 27;  // RC522 3개가 공유
constexpr int PIN_RFID_SS[3] = {5, 16, 17};  // 리더별 SS (아래 READER_* 순서)
constexpr int PIN_SERVO      = 13;
constexpr int PIN_BOND_KNOB  = 34;  // ADC1 (Wi-Fi를 켜면 ADC2 핀은 아날로그 입력 불가)
constexpr int PIN_TEST_ADC   = 35;  // ADC1
constexpr int PIN_BUZZER     = 25;  // 능동(액티브) 부저
constexpr int PIN_LED_RED    = 26;
constexpr int PIN_LED_YEL    = 32;
constexpr int PIN_LED_GRN    = 33;
constexpr int PIN_BUTTON     = 14;  // 시연 리셋 버튼 (GND로 연결, 내부 풀업)

// RC522 리더 번호
constexpr int READER_BOND  = 0;  // ③ 본딩 스테이션
constexpr int READER_TEST  = 1;  // ④ 파이널 테스트 스테이션
constexpr int READER_QUERY = 2;  // ⑤ 이력 조회 (면접관이 찍어 보는 곳)

// ---------- Wi-Fi (ESP32가 직접 AP가 됨) ----------
// 휴대폰/노트북에서 이 Wi-Fi에 접속한 뒤 http://192.168.4.1 을 연다.
constexpr char AP_SSID[] = "AMKOR-MINI-FAB";
constexpr char AP_PASS[] = "osat1234";  // 8자 이상

// ---------- ① 웨이퍼 맵 ----------
constexpr bool MATRIX_SERPENTINE   = false;  // 매트릭스 배선이 지그재그면 true
constexpr uint8_t MATRIX_BRIGHTNESS = 40;    // 0~255. 전류 때문에 낮게 유지
constexpr int WAFER_DEFECT_PERCENT = 10;     // 불량 다이 비율(%)
constexpr int WAFER_PROBE_STEP_MS  = 60;     // 다이 하나 검사하는 연출 시간

// ---------- ③ 본딩 공정 변수 (모의 온도, °C) ----------
constexpr float BOND_KNOB_MIN_C = 150.0f;  // 노브를 끝까지 돌렸을 때
constexpr float BOND_KNOB_MAX_C = 250.0f;
constexpr float BOND_TARGET_C   = 200.0f;
constexpr float BOND_LCL_C      = 185.0f;  // 관리 하한
constexpr float BOND_UCL_C      = 215.0f;  // 관리 상한

// ---------- ④ 오픈/숏 테스트 (측정 전압, mV) ----------
// 회로: 3.3V - 기준저항 10k - [ADC] - 패키지 - GND
// 양품 10kΩ(또는 3.3kΩ x3) ≈ 1650mV, 숏 ≈ 0mV, 오픈 ≈ 3100mV 이상
// ESP32 ADC는 보드마다 오차가 있으니 실제로 재 보고 조정하세요.
constexpr int TEST_SHORT_MV   = 200;   // 이하면 SHORT
constexpr int TEST_OPEN_MV    = 2900;  // 이상이면 OPEN
constexpr int TEST_PASS_LO_MV = 1450;  // PASS 구간
constexpr int TEST_PASS_HI_MV = 1850;

// ---------- ④ Bin 분류 서보 각도 ----------
constexpr int SERVO_HOME = 90;
constexpr int SERVO_BIN_ANGLE[4] = {90, 30, 90, 150};  // [0]=미사용, BIN1, BIN2, BIN3
constexpr uint32_t SERVO_RETURN_MS = 1500;
