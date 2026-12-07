#include "trace.h"
#include <SPI.h>
#include <MFRC522.h>
#include "config.h"

static MFRC522 readers[3] = {
    MFRC522(PIN_RFID_SS[0], PIN_RFID_RST),
    MFRC522(PIN_RFID_SS[1], PIN_RFID_RST),
    MFRC522(PIN_RFID_SS[2], PIN_RFID_RST),
};

void traceSetup() {
  // 초기화 중 다른 리더가 SPI 버스에 끼어들지 않도록 SS를 먼저 모두 HIGH로
  for (int ss : PIN_RFID_SS) {
    pinMode(ss, OUTPUT);
    digitalWrite(ss, HIGH);
  }
  SPI.begin();  // ESP32 기본: SCK 18, MISO 19, MOSI 23
  for (int i = 0; i < 3; i++) {
    readers[i].PCD_Init();
    Serial.printf("[RFID] 리더 %d: ", i);
    readers[i].PCD_DumpVersionToSerial();  // "Unknown"이면 배선 확인
  }
}

void traceLoop(ScanHandler onScan) {
  for (int i = 0; i < 3; i++) {
    MFRC522& r = readers[i];
    if (!r.PICC_IsNewCardPresent() || !r.PICC_ReadCardSerial()) continue;

    String uid;
    for (byte b = 0; b < r.uid.size; b++) {
      if (r.uid.uidByte[b] < 0x10) uid += '0';
      uid += String(r.uid.uidByte[b], HEX);
    }
    uid.toUpperCase();
    // 태그를 HALT 상태로 → 떼었다가 다시 대야 또 읽힌다 (중복 인식 방지)
    r.PICC_HaltA();
    r.PCD_StopCrypto1();
    onScan(i, uid);
  }
}
