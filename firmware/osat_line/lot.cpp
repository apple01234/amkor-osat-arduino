#include "lot.h"

// 태그를 미리 등록하는 표입니다. 시리얼 모니터(115200)에 찍히는 UID를 복사해 넣으세요.
// 등록하지 않은 태그는 처음 찍힐 때 LOT-101, LOT-102 ... (일반 패키지)로 자동 등록됩니다.
struct KnownLot {
  const char* uid;
  const char* name;
  LotType type;
};
static const KnownLot KNOWN[] = {
    {"04A1B2C3D4E580", "LOT-0042", LotType::CHIPLET},  // 예시: 2.5D 패키지 트레이
    {"04A1B2C3D4E581", "LOT-0043", LotType::STD},
};

static Lot lots[MAX_LOTS];
static int count = 0;
static int selected = -1;

Lot* lotFindOrCreate(const String& uid) {
  for (int i = 0; i < count; i++) {
    if (lots[i].uid == uid) return &lots[i];
  }
  if (count >= MAX_LOTS) return nullptr;

  Lot& lot = lots[count++];
  lot = Lot();
  lot.uid = uid;
  lot.name = "LOT-" + String(100 + count);
  for (const KnownLot& k : KNOWN) {
    if (uid.equalsIgnoreCase(k.uid)) {
      lot.name = k.name;
      lot.type = k.type;
    }
  }
  return &lot;
}

void lotAddStep(Lot& lot, const char* st, float value, bool ok) {
  if (lot.nSteps >= MAX_STEPS) return;
  lot.steps[lot.nSteps++] = Step{st, (uint32_t)(millis() / 1000), value, ok};
}

void lotResetAll() {
  count = 0;
  selected = -1;
}

int lotCount() { return count; }
Lot& lotAt(int i) { return lots[i]; }

void lotSelect(const Lot* lot) { selected = lot ? int(lot - lots) : -1; }
const Lot* lotSelected() { return selected >= 0 ? &lots[selected] : nullptr; }

const char* lotStateName(LotState s) {
  switch (s) {
    case LotState::WAIT: return "WAIT";
    case LotState::RUN:  return "RUN";
    case LotState::HOLD: return "HOLD";
    case LotState::PASS: return "PASS";
    case LotState::FAIL: return "FAIL";
  }
  return "?";
}

const char* lotTypeName(LotType t) { return t == LotType::CHIPLET ? "2.5D" : "STD"; }
