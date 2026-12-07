// AMKOR Mini Fab: 반도체 후공정 모형 (Arduino Uno 하나로 전체 구동)
//
// ① 웨이퍼 맵      wafermap.*  8x8 LED로 프로브 테스트 연출
// ③ 본딩 + 홀드    bond.*      노브 = 본딩 온도, 관리 한계 이탈 시 Lot 자동 HOLD
// ④ 파이널 테스트  tester.*    오픈/숏 측정 → Bin 판정 → 서보 분류
// ⑤ 이력 추적      trace.*     RC522 3개 (본딩/테스트/조회), 조회 결과는 OLED에
//    Lot 기록      lot.*       Lot별 공정 이력과 원인
//    입출력        io.*        OLED, LED, 부저, 리셋 버튼
//
// 필요한 라이브러리(라이브러리 매니저): MFRC522, Adafruit NeoPixel, SSD1306Ascii
// (Servo는 기본 포함). 보드: "Arduino Uno"
// 시리얼 모니터 115200. 시리얼 플로터를 열면 본딩 온도 관리도가 보인다.

#include "config.h"
#include "lot.h"
#include "io.h"
#include "wafermap.h"
#include "bond.h"
#include "tester.h"
#include "trace.h"

// ---------- ③ 본딩 스테이션 ----------
static void stationBond(Lot& lot) {
  char line[22], v[8];
  if (lot.state == LotState::HOLD) {
    ioLed(Led::RED);
    ioBeep(800);
    ioMessage(lot.name, "ALREADY ON HOLD");
    return;
  }
  int16_t d = bondReadD();
  bool ok = bondInSpec(d);
  lotAddStep(lot, StepKind::BOND, d, ok);
  snprintf(line, sizeof line, "%s %sC", lot.name, ioDeci(d, v));

  if (ok) {
    lot.state = LotState::RUN;
    ioLed(Led::YELLOW);
    ioBeep(80);
    ioMessage("BOND OK", line);
  } else {
    lot.state = LotState::HOLD;  // 풀오토메이션: 사람이 놓쳐도 시스템이 막는다
    ioLed(Led::RED);
    ioBeep(800);
    ioMessage("AUTO HOLD", line, "OUT OF SPEC");
  }
}

// ---------- ④ 파이널 테스트 스테이션 ----------
static void stationTest(Lot& lot) {
  char big[12], line[22];
  if (lot.state == LotState::HOLD) {
    lotAddStep(lot, StepKind::BLOCK, 0, false);
    ioLed(Led::RED);
    ioBeep(800);
    ioMessage("HOLD LOT", "BLOCKED", lot.name);
    return;
  }
  if (lot.state == LotState::WAIT) {  // 본딩을 거치지 않고 왔다
    lotAddStep(lot, StepKind::ROUTE, 0, false);
    ioLed(Led::RED);
    ioBeep(800);
    ioMessage("ROUTE ERR", "BOND FIRST", lot.name);
    return;
  }

  TestResult r = testerRun();
  lotAddStep(lot, StepKind::TEST, r.mv, r.bin == 1);
  lot.bin = r.bin;
  lot.state = (r.bin == 1) ? LotState::PASS : LotState::FAIL;
  testerSort(r.bin);

  ioLed(r.bin == 1 ? Led::GREEN : Led::RED);
  ioBeep(r.bin == 1 ? 80 : 400);
  snprintf(big, sizeof big, "BIN%d %s", r.bin, r.reason);
  snprintf(line, sizeof line, "%s %dmV", lot.name, r.mv);
  ioMessage(big, line);
}

// ---------- ⑤ 조회: OLED에 Lot 상태와 원인을 보여준다 ----------
static void stationQuery(Lot& lot) {
  char state[22], cause[22], v[8];
  snprintf(state, sizeof state, "%s %s BIN%d", lotTypeName(lot.type), lotStateName(lot.state), lot.bin);

  const Step* c = lotCause(lot);
  if (!c) snprintf(cause, sizeof cause, "NO DEFECT");
  else if (c->st == StepKind::BOND) snprintf(cause, sizeof cause, "BOND %sC OUT", ioDeci(c->value, v));
  else if (c->st == StepKind::TEST) snprintf(cause, sizeof cause, "TEST %dmV", c->value);
  else snprintf(cause, sizeof cause, "SKIPPED BOND");

  ioBeep(50);
  ioMessage(lot.name, state, cause, 6000);
  lotPrint(lot);  // 시리얼 모니터에는 이력 전체
}

static void onScan(uint8_t reader, const char* uid) {
  Serial.print(F("[RFID] 리더 "));
  Serial.print(reader);
  Serial.print(F("  UID "));
  Serial.println(uid);
  Lot* lot = lotFindOrCreate(uid);
  if (!lot) {
    ioBeep(500);
    ioMessage("LOT FULL", "PRESS RESET");
    return;
  }
  if (reader == READER_BOND) stationBond(*lot);
  else if (reader == READER_TEST) stationTest(*lot);
  else stationQuery(*lot);
}

static void resetDemo() {
  lotResetAll();
  wafermapNew();
  testerHome();
  ioLed(Led::OFF);
  ioMessage("RESET", "NEW WAFER LOADED", "", 1500);
}

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(PIN_TEST_ADC) ^ micros());
  ioSetup();
  wafermapSetup();
  bondSetup();
  testerSetup();
  traceSetup();
  ioMessage("MINI FAB", "READY", "", 1500);
}

void loop() {
  traceLoop(onScan);
  wafermapLoop();
  bondLoop();
  testerLoop();
  ioLoop();

  if (ioButtonPressed()) resetDemo();

  // 기본 화면: 본딩 온도 + 웨이퍼 수율 (0.2초마다 확인, 바뀔 때만 다시 그림)
  static uint32_t lastHome = 0;
  if (millis() - lastHome > 200) {
    lastHome = millis();
    char big[12], sub[16], v[8];
    int16_t d = bondReadD();
    snprintf(big, sizeof big, "%sC %s", ioDeci(d, v), bondInSpec(d) ? "OK" : "OUT");
    snprintf(sub, sizeof sub, "KGD %d/%d", wafermapGood(), wafermapTotal());
    ioHome("BOND (SPEC 185-215)", big, sub);
  }
}
