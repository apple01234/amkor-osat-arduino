// ① 웨이퍼 맵: 8x8 LED 매트릭스 위의 원형 웨이퍼(다이 52개)를 프로브 테스트하는 연출.
// 불량 다이는 빨간색으로 표시되고, 양품 다이(KGD)만 다음 공정에 쓴다는 개념을 보여준다.
#pragma once
#include <Arduino.h>

void wafermapSetup();
void wafermapLoop();
void wafermapNew();  // 새 웨이퍼를 올리고 프로브 테스트를 다시 시작
bool wafermapProbing();
int wafermapGood();
int wafermapTotal();
// 64글자: '.'=웨이퍼 밖, '?'=미검사, 'G'=양품, 'B'=불량 (행 우선, 왼쪽 위부터)
String wafermapString();
