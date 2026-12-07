# amkor-osat-arduino
앰코테크놀로지 반도체 후공정(OSAT) 아두이노 모형 프로젝트

- [PLAN.md](PLAN.md): 컨셉, 시연 시나리오, 역할 분담, 15일 일정, 통합 약속
- [PARTS.md](PARTS.md): 부품 구매 목록 (납땜 없는 구성)
- [docs/index.html](docs/index.html): 구현 가이드 웹페이지 + 라인 시뮬레이터 (브라우저로 열기). 소스는 [web/](web/) (React + Tailwind)
- [docs/demo.mp4](docs/demo.mp4): 시뮬레이터로 만든 시연 영상 (실물 촬영 아님)
- [docs/script.md](docs/script.md): 3분 발표 대본, 30초 자기소개, 역할별 「본인이 한 일」 1분 답변
- [art/poster.png](art/poster.png): 발표 포스터·표지 ([PDF](art/poster.pdf), 디자인 철학 [poster-philosophy.md](art/poster-philosophy.md))
- [art/known-good.html](art/known-good.html): 표지용 제너러티브 아트 (브라우저로 열기, 철학 [known-good.md](art/known-good.md))
- [firmware/osat_line/](firmware/osat_line/): Arduino Uno 펌웨어 (Arduino IDE에서 `osat_line.ino` 열기)

## 웹페이지 고치기

```bash
cd web
pnpm install
pnpm dev                      # 개발 서버
pnpm bundle                   # 하나의 HTML로 묶어 docs/index.html에 덮어쓰기
```

시뮬레이터 로직은 `web/src/fab.ts`, 화면은 `web/src/Line.tsx`·`web/src/App.tsx`, 가이드 표 내용은 `web/src/data.ts`에 있습니다.
