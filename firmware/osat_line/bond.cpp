#include "bond.h"
#include "config.h"

constexpr int LIVE_N = 60;
static float live[LIVE_N];
static int liveCount = 0;  // 쌓인 개수 (최대 LIVE_N)
static int liveHead = 0;   // 다음에 쓸 위치
static uint32_t nextSampleAt = 0;

void bondSetup() {
  pinMode(PIN_BOND_KNOB, INPUT);
}

float bondReadC() {
  uint32_t sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_BOND_KNOB);  // 0~4095
  float ratio = (sum / 8.0f) / 4095.0f;
  return BOND_KNOB_MIN_C + ratio * (BOND_KNOB_MAX_C - BOND_KNOB_MIN_C);
}

bool bondInSpec(float c) { return c >= BOND_LCL_C && c <= BOND_UCL_C; }

void bondLoop() {
  if ((int32_t)(millis() - nextSampleAt) < 0) return;
  nextSampleAt = millis() + 1000;
  live[liveHead] = bondReadC();
  liveHead = (liveHead + 1) % LIVE_N;
  if (liveCount < LIVE_N) liveCount++;
}

String bondLiveJson() {
  String s = "[";
  int start = (liveHead - liveCount + LIVE_N) % LIVE_N;  // 가장 오래된 값부터
  for (int k = 0; k < liveCount; k++) {
    if (k) s += ',';
    s += String(live[(start + k) % LIVE_N], 1);
  }
  s += ']';
  return s;
}
