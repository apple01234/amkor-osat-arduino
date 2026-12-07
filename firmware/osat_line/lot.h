// Lot(트레이) 데이터: NFC 태그 UID 하나 = Lot 하나.
#pragma once
#include <Arduino.h>

constexpr int MAX_LOTS  = 20;
constexpr int MAX_STEPS = 8;

enum class LotType : uint8_t { STD, CHIPLET };  // 일반 패키지 / 2.5D(칩렛) 패키지
enum class LotState : uint8_t { WAIT, RUN, HOLD, PASS, FAIL };

// 공정 이력 한 줄. st: "BOND" | "TEST" | "BLOCK"(홀드로 투입 차단) | "ROUTE"(공정 순서 오류)
struct Step {
  const char* st;
  uint32_t t;   // 부팅 후 경과 초
  float value;  // BOND: 온도(°C), TEST: 측정 전압(mV)
  bool ok;
};

struct Lot {
  String uid;
  String name;
  LotType type = LotType::STD;
  LotState state = LotState::WAIT;
  Step steps[MAX_STEPS];
  uint8_t nSteps = 0;
  uint8_t bin = 0;  // 0 = 아직 테스트 안 함
};

Lot* lotFindOrCreate(const String& uid);  // 꽉 차면 nullptr
void lotAddStep(Lot& lot, const char* st, float value, bool ok);
void lotResetAll();
int lotCount();
Lot& lotAt(int i);
void lotSelect(const Lot* lot);
const Lot* lotSelected();

const char* lotStateName(LotState s);
const char* lotTypeName(LotType t);
