#include "trace.h"
#include <SPI.h>
#include <MFRC522.h>
#include "config.h"
#include "lot.h"

static MFRC522 readers[3] = {
    MFRC522(PIN_RFID_SS[0], PIN_RFID_RST),
    MFRC522(PIN_RFID_SS[1], PIN_RFID_RST),
    MFRC522(PIN_RFID_SS[2], PIN_RFID_RST),
};

void traceSetup() {
  // 초기화 중 다른 리더가 SPI 버스에 끼어들지 않도록 SS를 먼저 모두 HIGH로
  for (uint8_t ss : PIN_RFID_SS) {
    pinMode(ss, OUTPUT);
    digitalWrite(ss, HIGH);
  }
  SPI.begin();  // 우노 고정 핀: MOSI 11, MISO 12, SCK 13
  for (uint8_t i = 0; i < 3; i++) {
    readers[i].PCD_Init();
    Serial.print(F("[RFID] 리더 "));
    Serial.print(i);
    Serial.print(F(": "));
    readers[i].PCD_DumpVersionToSerial();  // "Unknown"이면 배선·3.3V 확인
  }
}

void traceLoop(ScanHandler onScan) {
  static const char HEX_DIGITS[] = "0123456789ABCDEF";
  for (uint8_t i = 0; i < 3; i++) {
    MFRC522& r = readers[i];
    if (!r.PICC_IsNewCardPresent() || !r.PICC_ReadCardSerial()) continue;

    char uid[UID_LEN];
    uint8_t n = 0;
    for (byte b = 0; b < r.uid.size && n + 2 < UID_LEN; b++) {
      uid[n++] = HEX_DIGITS[r.uid.uidByte[b] >> 4];
      uid[n++] = HEX_DIGITS[r.uid.uidByte[b] & 0x0F];
    }
    uid[n] = '\0';
    // 태그를 HALT 상태로 → 떼었다가 다시 대야 또 읽힌다 (중복 인식 방지)
    r.PICC_HaltA();
    r.PCD_StopCrypto1();
    onScan(i, uid);
  }
}
