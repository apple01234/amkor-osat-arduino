#include "lot.h"
#include "io.h"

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
static uint8_t count = 0;

Lot* lotFindOrCreate(const char* uid) {
  for (uint8_t i = 0; i < count; i++) {
    if (strcmp(lots[i].uid, uid) == 0) return &lots[i];
  }
  if (count >= MAX_LOTS) return nullptr;

  Lot& lot = lots[count++];
  memset(&lot, 0, sizeof lot);
  strncpy(lot.uid, uid, UID_LEN - 1);
  snprintf(lot.name, NAME_LEN, "LOT-%d", 100 + count);
  lot.type = LotType::STD;
  lot.state = LotState::WAIT;
  for (const KnownLot& k : KNOWN) {
    if (strcasecmp(uid, k.uid) == 0) {
      strncpy(lot.name, k.name, NAME_LEN - 1);
      lot.type = k.type;
    }
  }
  return &lot;
}

void lotAddStep(Lot& lot, StepKind st, int16_t value, bool ok) {
  if (lot.nSteps >= MAX_STEPS) {  // 꽉 차면 가장 오래된 기록을 밀어낸다
    memmove(lot.steps, lot.steps + 1, sizeof(Step) * (MAX_STEPS - 1));
    lot.nSteps = MAX_STEPS - 1;
  }
  lot.steps[lot.nSteps++] = Step{st, (uint16_t)(millis() / 1000), value, ok};
}

void lotResetAll() { count = 0; }

const Step* lotCause(const Lot& lot) {
  for (int8_t i = lot.nSteps - 1; i >= 0; i--) {
    if (!lot.steps[i].ok && lot.steps[i].st != StepKind::BLOCK) return &lot.steps[i];
  }
  return nullptr;
}

void lotPrint(const Lot& lot) {
  char v[8];
  Serial.print(F("[LOT] "));
  Serial.print(lot.name);
  Serial.print(' ');
  Serial.print(lotTypeName(lot.type));
  Serial.print(' ');
  Serial.print(lotStateName(lot.state));
  Serial.print(F(" BIN "));
  Serial.println(lot.bin);
  for (uint8_t i = 0; i < lot.nSteps; i++) {
    const Step& s = lot.steps[i];
    Serial.print(F("      T+"));
    Serial.print(s.t);
    Serial.print(F("s "));
    Serial.print(lotStepName(s.st));
    Serial.print(' ');
    if (s.st == StepKind::BOND) {
      Serial.print(ioDeci(s.value, v));
      Serial.print('C');
    } else if (s.st == StepKind::TEST) {
      Serial.print(s.value);
      Serial.print(F("mV"));
    }
    Serial.println(s.ok ? F(" OK") : F(" NG"));
  }
}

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

const char* lotStepName(StepKind k) {
  switch (k) {
    case StepKind::BOND:  return "BOND";
    case StepKind::TEST:  return "TEST";
    case StepKind::BLOCK: return "BLOCK";
    case StepKind::ROUTE: return "ROUTE";
  }
  return "?";
}
