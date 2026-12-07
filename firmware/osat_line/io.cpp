#include "io.h"
#include <Wire.h>
#include <SSD1306Ascii.h>
#include <SSD1306AsciiWire.h>
#include "config.h"

// 우노는 RAM이 2KB라, 화면 버퍼(1KB)가 필요 없는 글자 전용 라이브러리 SSD1306Ascii를 쓴다.
static SSD1306AsciiWire oled;
static bool oledOk = false;
static uint32_t messageUntil = 0;
static uint32_t buzzerOffAt = 0;
static bool buzzerOn = false;
static bool homeDirty = true;
static char lastHome[48] = "";

static bool lastButton = HIGH;
static uint32_t lastButtonChange = 0;

void ioSetup() {
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_YEL, OUTPUT);
  pinMode(PIN_LED_GRN, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  ioLed(Led::OFF);

  Wire.begin();
  Wire.beginTransmission(0x3C);
  oledOk = Wire.endTransmission() == 0;
  if (!oledOk) {
    Serial.println(F("[IO] OLED를 찾지 못함 (주소 0x3C, SDA=A4 SCL=A5 확인)"));
    return;
  }
  oled.begin(&Adafruit128x64, 0x3C);
  oled.setFont(System5x7);
  oled.clear();
}

void ioLoop() {
  if (buzzerOn && (int32_t)(millis() - buzzerOffAt) >= 0) {
    digitalWrite(PIN_BUZZER, LOW);
    buzzerOn = false;
  }
}

void ioLed(Led led) {
  digitalWrite(PIN_LED_RED, led == Led::RED);
  digitalWrite(PIN_LED_YEL, led == Led::YELLOW);
  digitalWrite(PIN_LED_GRN, led == Led::GREEN);
}

void ioBeep(uint16_t ms) {
  digitalWrite(PIN_BUZZER, HIGH);
  buzzerOn = true;
  buzzerOffAt = millis() + ms;
}

void ioMessage(const char* big, const char* line2, const char* line3, uint16_t ms) {
  Serial.print(F("[MSG] "));
  Serial.print(big);
  Serial.print(F(" / "));
  Serial.print(line2);
  if (*line3) {
    Serial.print(F(" / "));
    Serial.print(line3);
  }
  Serial.println();
  homeDirty = true;
  if (!oledOk) return;
  messageUntil = millis() + ms;
  oled.clear();
  oled.set2X();
  oled.setCursor(0, 1);
  oled.println(big);
  oled.set1X();
  oled.setCursor(0, 5);
  oled.println(line2);
  oled.setCursor(0, 6);
  oled.println(line3);
}

void ioHome(const char* title, const char* big, const char* sub) {
  if (!oledOk || (int32_t)(millis() - messageUntil) < 0) return;
  // 깜빡임을 막으려고 내용이 바뀔 때만 다시 그린다
  char now[48];
  snprintf(now, sizeof now, "%s|%s|%s", title, big, sub);
  if (!homeDirty && strcmp(now, lastHome) == 0) return;
  strcpy(lastHome, now);
  homeDirty = false;

  oled.clear();
  oled.set1X();
  oled.setCursor(0, 0);
  oled.println(title);
  oled.set2X();
  oled.setCursor(0, 2);
  oled.println(big);
  oled.set1X();
  oled.setCursor(0, 6);
  oled.println(sub);
}

bool ioButtonPressed() {
  bool now = digitalRead(PIN_BUTTON);
  if (now != lastButton && millis() - lastButtonChange > 50) {
    lastButtonChange = millis();
    lastButton = now;
    return now == LOW;
  }
  return false;
}

char* ioDeci(int16_t d, char* buf) {
  // AVR의 snprintf는 %f를 지원하지 않아 정수로 나눠 찍는다
  snprintf(buf, 8, "%d.%d", d / 10, abs(d % 10));
  return buf;
}
