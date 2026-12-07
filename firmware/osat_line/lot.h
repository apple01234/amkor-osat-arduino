// Lot(트레이) 데이터: NFC 태그 UID 하나 = Lot 하나.
// 우노는 RAM이 2KB뿐이라 String 대신 고정 길이 글자 배열을 쓰고, 개수도 작게 잡는다.
#pragma once
#include <Arduino.h>

constexpr uint8_t MAX_LOTS  = 6;   // 시연에는 3~4개면 충분. 늘리면 RAM이 모자랄 수 있음
constexpr uint8_t MAX_STEPS = 4;
constexpr uint8_t UID_LEN   = 21;  // 7바이트 UID = 16진수 14글자 (+여유, 끝 표시)
constexpr uint8_t NAME_LEN  = 9;   // "LOT-0042" + 끝 표시

enum class LotType : uint8_t { STD, CHIPLET };  // 일반 패키지 / 2.5D(칩렛) 패키지
enum class LotState : uint8_t { WAIT, RUN, HOLD, PASS, FAIL };
// BLOCK = 홀드라서 테스트 투입 차단, ROUTE = 본딩을 건너뛴 공정 순서 오류
enum class StepKind : uint8_t { BOND, TEST, BLOCK, ROUTE };

// 공정 이력 한 줄
struct Step {
  StepKind st;
  uint16_t t;   // 부팅 후 경과 초
  int16_t value;  // BOND: 온도(0.1°C 단위), TEST: 측정 전압(mV)
  bool ok;
};

struct Lot {
  char uid[UID_LEN];
  char name[NAME_LEN];
  LotType type;
  LotState state;
  Step steps[MAX_STEPS];
  uint8_t nSteps;
  uint8_t bin;  // 0 = 아직 테스트 안 함
};

Lot* lotFindOrCreate(const char* uid);  // 꽉 차면 nullptr
void lotAddStep(Lot& lot, StepKind st, int16_t value, bool ok);
void lotResetAll();
// 마지막으로 실패한 공정 (없으면 nullptr). 이력 조회에서 "원인"으로 보여준다.
const Step* lotCause(const Lot& lot);
void lotPrint(const Lot& lot);  // 이력 전체를 시리얼 모니터에 찍는다

const char* lotStateName(LotState s);
const char* lotTypeName(LotType t);
const char* lotStepName(StepKind k);
