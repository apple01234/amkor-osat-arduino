#include "io.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

static Adafruit_SSD1306 oled(128, 64, &Wire, -1);
static bool oledOk = false;
static uint32_t messageUntil = 0;
static uint32_t buzzerOffAt = 0;
static bool buzzerOn = false;

static bool lastButton = HIGH;
static uint32_t lastButtonChange = 0;

void ioSetup() {
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_YEL, OUTPUT);
  pinMode(PIN_LED_GRN, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  ioLed(Led::OFF);

  Wire.begin(PIN_SDA, PIN_SCL);
  oledOk = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (!oledOk) {
    Serial.println("[IO] OLED를 찾지 못함 (주소 0x3C, 배선 확인)");
    return;
  }
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.display();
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

void ioMessage(const String& line1, const String& line2, uint16_t ms) {
  Serial.printf("[MSG] %s / %s\n", line1.c_str(), line2.c_str());
  if (!oledOk) return;
  messageUntil = millis() + ms;
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(0, 8);
  oled.println(line1);
  oled.setTextSize(1);
  oled.setCursor(0, 40);
  oled.println(line2);
  oled.display();
}

void ioHome(const String& title, const String& big, const String& sub) {
  if (!oledOk || (int32_t)(millis() - messageUntil) < 0) return;
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println(title);
  oled.setTextSize(2);
  oled.setCursor(0, 18);
  oled.println(big);
  oled.setTextSize(1);
  oled.setCursor(0, 48);
  oled.println(sub);
  oled.display();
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
