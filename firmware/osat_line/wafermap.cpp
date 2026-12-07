#include "wafermap.h"
#include <Adafruit_NeoPixel.h>
#include "config.h"

enum : uint8_t { NONE, UNTESTED, GOOD, BAD };

static Adafruit_NeoPixel px(64, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);
static uint8_t die[64];   // 화면에 보이는 상태
static bool isBad[64];    // 미리 정해 둔 정답 (검사하면서 드러남)
static int probeIdx = -1; // 지금 검사 중인 칸, -1이면 검사 끝
static uint32_t nextStepAt = 0;

static bool onWafer(int x, int y) {
  float dx = x - 3.5f, dy = y - 3.5f;
  return dx * dx + dy * dy <= 16.0f;  // 반지름 4 → 다이 52개
}

static int pixelIndex(int x, int y) {
  if (MATRIX_SERPENTINE && (y & 1)) return y * 8 + (7 - x);
  return y * 8 + x;
}

static uint32_t colorOf(uint8_t s) {
  switch (s) {
    case UNTESTED: return px.Color(0, 0, 25);
    case GOOD:     return px.Color(0, 120, 0);
    case BAD:      return px.Color(150, 0, 0);
  }
  return 0;
}

static void render() {
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      int i = y * 8 + x;
      uint32_t c = (i == probeIdx) ? px.Color(120, 120, 120) : colorOf(die[i]);
      px.setPixelColor(pixelIndex(x, y), c);
    }
  }
  px.show();
}

void wafermapSetup() {
  px.begin();
  px.setBrightness(MATRIX_BRIGHTNESS);
  wafermapNew();
}

void wafermapNew() {
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      int i = y * 8 + x;
      die[i] = onWafer(x, y) ? UNTESTED : NONE;
      isBad[i] = random(100) < WAFER_DEFECT_PERCENT;
    }
  }
  probeIdx = -1;
  nextStepAt = millis();
  // 첫 번째 웨이퍼 칸부터 검사 시작
  for (int i = 0; i < 64; i++) {
    if (die[i] != NONE) { probeIdx = i; break; }
  }
  render();
}

void wafermapLoop() {
  if (probeIdx < 0 || (int32_t)(millis() - nextStepAt) < 0) return;
  nextStepAt = millis() + WAFER_PROBE_STEP_MS;

  die[probeIdx] = isBad[probeIdx] ? BAD : GOOD;
  int next = -1;
  for (int i = probeIdx + 1; i < 64; i++) {
    if (die[i] != NONE) { next = i; break; }
  }
  probeIdx = next;
  render();
}

bool wafermapProbing() { return probeIdx >= 0; }

int wafermapGood() {
  int n = 0;
  for (uint8_t s : die) n += (s == GOOD);
  return n;
}

int wafermapTotal() {
  int n = 0;
  for (uint8_t s : die) n += (s != NONE);
  return n;
}

String wafermapString() {
  static const char SYM[] = {'.', '?', 'G', 'B'};
  String s;
  s.reserve(64);
  for (uint8_t st : die) s += SYM[st];
  return s;
}
