// AMKOR Mini Fab: 반도체 후공정 모형 (ESP32 하나로 전체 구동)
//
// ① 웨이퍼 맵      wafermap.*  8x8 LED로 프로브 테스트 연출
// ③ 본딩 + 홀드    bond.*      노브 = 본딩 온도, 관리 한계 이탈 시 Lot 자동 HOLD
// ④ 파이널 테스트  tester.*    오픈/숏 측정 → Bin 판정 → 서보 분류
// ⑤ 이력 추적      trace.*     RC522 3개 (본딩/테스트/조회)
//    대시보드      web.*       Wi-Fi "AMKOR-MINI-FAB" → http://192.168.4.1
//    입출력        io.*        OLED, LED, 부저, 리셋 버튼
//
// 필요한 라이브러리(라이브러리 매니저): MFRC522, Adafruit NeoPixel,
// Adafruit SSD1306(+Adafruit GFX), ESP32Servo
// 보드: "ESP32 Dev Module" (esp32 by Espressif Systems)

#include "config.h"
#include "lot.h"
#include "io.h"
#include "wafermap.h"
#include "bond.h"
#include "tester.h"
#include "trace.h"
#include "web.h"

// ---------- ③ 본딩 스테이션 ----------
static void stationBond(Lot& lot) {
  if (lot.state == LotState::HOLD) {
    ioLed(Led::RED);
    ioBeep(800);
    ioMessage(lot.name, "ALREADY ON HOLD");
    return;
  }
  float c = bondReadC();
  bool ok = bondInSpec(c);
  lotAddStep(lot, "BOND", c, ok);

  if (ok) {
    lot.state = LotState::RUN;
    ioLed(Led::YELLOW);
    ioBeep(80);
    ioMessage("BOND OK", lot.name + "  " + String(c, 1) + "C");
  } else {
    lot.state = LotState::HOLD;  // 풀오토메이션: 사람이 놓쳐도 시스템이 막는다
    ioLed(Led::RED);
    ioBeep(800);
    ioMessage("AUTO HOLD", lot.name + " " + String(c, 1) + "C OUT");
  }
}

// ---------- ④ 파이널 테스트 스테이션 ----------
static void stationTest(Lot& lot) {
  if (lot.state == LotState::HOLD) {
    lotAddStep(lot, "BLOCK", 0, false);
    ioLed(Led::RED);
    ioBeep(800);
    ioMessage("HOLD LOT", "BLOCKED " + lot.name);
    return;
  }
  if (lot.state == LotState::WAIT) {  // 본딩을 거치지 않고 왔다
    lotAddStep(lot, "ROUTE", 0, false);
    ioLed(Led::RED);
    ioBeep(800);
    ioMessage("ROUTE ERR", "BOND FIRST " + lot.name);
    return;
  }

  TestResult r = testerRun();
  lotAddStep(lot, "TEST", r.mv, r.bin == 1);
  lot.bin = r.bin;
  lot.state = (r.bin == 1) ? LotState::PASS : LotState::FAIL;
  testerSort(r.bin);

  ioLed(r.bin == 1 ? Led::GREEN : Led::RED);
  ioBeep(r.bin == 1 ? 80 : 400);
  ioMessage("BIN " + String(r.bin) + " " + r.reason, lot.name + "  " + String(r.mv) + "mV");
}

// ---------- ⑤ 조회 ----------
static void stationQuery(Lot& lot) {
  lotSelect(&lot);
  ioBeep(50);
  ioMessage(lot.name, String(lotTypeName(lot.type)) + "  " + lotStateName(lot.state) + "  BIN " + lot.bin);
}

static void onScan(int reader, const String& uid) {
  Serial.printf("[RFID] 리더 %d  UID %s\n", reader, uid.c_str());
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
  ioMessage("RESET", "NEW WAFER LOADED", 1500);
}

void setup() {
  Serial.begin(115200);
  ioSetup();
  wafermapSetup();
  bondSetup();
  testerSetup();
  traceSetup();
  webSetup();
  ioMessage("MINI FAB", "READY", 1500);
}

void loop() {
  traceLoop(onScan);
  wafermapLoop();
  bondLoop();
  testerLoop();
  webLoop();
  ioLoop();

  if (ioButtonPressed()) resetDemo();

  // 기본 화면: 본딩 온도 + 웨이퍼 수율 (0.2초마다 갱신)
  static uint32_t lastHome = 0;
  if (millis() - lastHome > 200) {
    lastHome = millis();
    float c = bondReadC();
    ioHome("BOND (SPEC " + String(BOND_LCL_C, 0) + "-" + String(BOND_UCL_C, 0) + ")",
           String(c, 1) + "C " + (bondInSpec(c) ? "OK" : "OUT"),
           "KGD " + String(wafermapGood()) + "/" + String(wafermapTotal()));
  }
}
