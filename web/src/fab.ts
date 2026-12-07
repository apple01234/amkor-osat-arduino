// 라인 시뮬레이터. 판정 기준은 firmware/osat_line/config.h와 같다.
import { useEffect, useReducer, useRef } from 'react'

export const LCL = 185, UCL = 215, TGT = 200, KMIN = 150, KMAX = 250
const T = { short: 300, open: 4500, lo: 2250, hi: 2750 }
export const ANG = [90, 30, 90, 150] // [0]=중립, BIN1..3

export type LotType = 'STD' | '2.5D'
export type Defect = 'ok' | 'open' | 'short'
export type State = 'WAIT' | 'RUN' | 'HOLD' | 'PASS' | 'FAIL'
export type StepName = 'BOND' | 'TEST' | 'BLOCK' | 'ROUTE'
export type Step = { st: StepName; t: number; v: number; ok: boolean }
export type Lot = { name: string; type: LotType; defect: Defect; state: State; bin: number; steps: Step[] }
export type Die = 'N' | 'Q' | 'G' | 'B' // 원 밖, 미검사, 양품, 불량
export type Where = 'bond' | 'test' | 'query'
export type Spot = 'pkg' | Where
export type Led = '' | 'r' | 'y' | 'g'

export const STEP_KO: Record<StepName, string> = {
  BOND: '본딩', TEST: '파이널 테스트', BLOCK: '테스트 투입 차단 (HOLD)', ROUTE: '공정 순서 오류',
}

export function classify(mv: number): [number, string] {
  if (mv <= T.short) return [3, 'SHORT']
  if (mv >= T.open) return [3, 'OPEN']
  if (mv >= T.lo && mv <= T.hi) return [1, 'PASS']
  return [2, 'PARAM']
}
export const reasonKo = (mv: number) => { const r = classify(mv)[1]; return r === 'PARAM' ? '값 이탈' : r }
export const lastStep = (l: Lot, n: StepName) => [...l.steps].reverse().find(s => s.st === n)
export const inSpec = (c: number) => c >= LCL && c <= UCL

function measure(l: Lot) {
  const R = l.type === 'STD'
    ? (l.defect === 'open' ? Infinity : l.defect === 'short' ? 0 : 1e4)
    : (l.defect === 'open' ? Infinity : l.defect === 'short' ? 6600 : 9900)
  const mv = R === Infinity ? 4980 : (5000 * R) / (R + 1e4)
  return Math.max(0, Math.round(mv + Math.random() * 30 - 15))
}

export type Fab = {
  t0: number; lots: Lot[]; sel: Lot | null; hand: Lot | null; knob: number; live: number[]
  wafer: Die[]; bad: boolean[]; probe: number; msg: { a: string; b: string; c: string; until: number } | null
  led: Led; bins: number[]; seq: number; arm: number; busy: boolean; tokAt: Spot; flash: Where | null
  cap: [string, string]
}

const READY: [string, string] = ['READY', '자동 시연을 누르면 3분 시연 시나리오를 1분 안에 보여줍니다.']
const wait = (ms: number) => new Promise(r => setTimeout(r, ms))

function newWafer(S: Fab) {
  S.wafer = []; S.bad = []
  for (let i = 0; i < 64; i++) {
    const dx = (i % 8) - 3.5, dy = (i >> 3) - 3.5
    S.wafer.push(dx * dx + dy * dy <= 16 ? 'Q' : 'N')
    S.bad.push(Math.random() < 0.1)
  }
  S.probe = S.wafer.indexOf('Q')
}

export function kgd(S: Fab) {
  const tot = S.wafer.filter(s => s !== 'N').length, good = S.wafer.filter(s => s === 'G').length
  return { tot, good }
}

function createFab(): Fab {
  const S: Fab = {
    t0: Date.now(), lots: [], sel: null, hand: null, knob: 200, live: [], wafer: [], bad: [], probe: -1,
    msg: null, led: '', bins: [0, 0, 0, 0], seq: 41, arm: 90, busy: false, tokAt: 'pkg', flash: null, cap: READY,
  }
  newWafer(S)
  S.live = Array.from({ length: 40 }, () => 200 + Math.round((Math.random() * 8 - 4) * 2) / 2)
  return S
}

/** 화면 전체가 쓰는 라인 상태와 조작. 상태는 ref 하나에 두고, 바뀔 때마다 다시 그린다. */
export function useFab() {
  const ref = useRef<Fab | null>(null)
  const [, bump] = useReducer((n: number) => n + 1, 0)
  const armTimer = useRef(0)
  const flashTimer = useRef(0)
  if (!ref.current) ref.current = createFab()
  const S = ref.current
  const now = () => Math.floor((Date.now() - S.t0) / 1000)

  const msg = (a: string, b: string, c = '', ms = 3000) => { S.msg = { a, b, c, until: Date.now() + ms } }
  const step = (l: Lot, st: StepName, v: number, ok: boolean) => l.steps.push({ st, t: now(), v, ok })

  function sort(bin: number) {
    S.arm = ANG[bin]
    clearTimeout(armTimer.current)
    armTimer.current = window.setTimeout(() => { S.arm = 90; bump() }, 1500)
  }

  function newLot(type: LotType, defect: Defect) {
    const l: Lot = { name: 'LOT-00' + S.seq++, type, defect, state: 'WAIT', bin: 0, steps: [] }
    S.lots.push(l); S.hand = l; S.tokAt = 'pkg'
    bump()
    return l
  }

  function pick(l: Lot) { if (S.busy) return; S.hand = l; S.tokAt = 'pkg'; bump() }
  function setKnob(v: number) { S.knob = v; bump() }

  function scan(where: Where) {
    const l = S.hand
    if (!l) { msg('NO TRAY', 'PICK A LOT'); bump(); return }
    S.flash = where; S.tokAt = where
    clearTimeout(flashTimer.current)
    flashTimer.current = window.setTimeout(() => { S.flash = null; bump() }, 700)
    if (where === 'bond') {
      if (l.state === 'HOLD') { S.led = 'r'; msg(l.name, 'ALREADY ON HOLD') }
      else {
        const c = S.knob, ok = inSpec(c)
        step(l, 'BOND', c, ok)
        if (ok) { l.state = 'RUN'; S.led = 'y'; msg('BOND OK', `${l.name} ${c.toFixed(1)}C`) }
        else { l.state = 'HOLD'; S.led = 'r'; msg('AUTO HOLD', `${l.name} ${c.toFixed(1)}C`, 'OUT OF SPEC') }
      }
    }
    if (where === 'test') {
      if (l.state === 'HOLD') { step(l, 'BLOCK', 0, false); S.led = 'r'; msg('HOLD LOT', 'BLOCKED', l.name) }
      else if (l.state === 'WAIT') { step(l, 'ROUTE', 0, false); S.led = 'r'; msg('ROUTE ERR', 'BOND FIRST', l.name) }
      else {
        const mv = measure(l), [bin, r] = classify(mv)
        step(l, 'TEST', mv, bin === 1)
        l.bin = bin; l.state = bin === 1 ? 'PASS' : 'FAIL'; S.bins[bin]++
        sort(bin)
        S.led = bin === 1 ? 'g' : 'r'
        msg(`BIN${bin} ${r}`, `${l.name} ${mv}mV`)
      }
    }
    if (where === 'query') {
      // 펌웨어와 같이: 마지막으로 실패한 공정(투입 차단 제외)을 원인으로 OLED에 띄운다
      const bad = [...l.steps].reverse().find(s => !s.ok && s.st !== 'BLOCK')
      const cause = !bad ? 'NO DEFECT' : bad.st === 'BOND' ? `BOND ${bad.v.toFixed(1)}C OUT` : bad.st === 'TEST' ? `TEST ${bad.v}mV` : 'SKIPPED BOND'
      S.sel = l; msg(l.name, `${l.type} ${l.state} BIN${l.bin}`, cause, 6000)
    }
    bump()
  }

  function reset() {
    Object.assign(S, { lots: [], sel: null, hand: null, bins: [0, 0, 0, 0], seq: 41, knob: 200, live: [], led: '', tokAt: 'pkg', cap: READY })
    newWafer(S); msg('RESET', 'NEW WAFER LOADED'); bump()
  }

  async function knobTo(v: number, ms: number) {
    const a = S.knob, n = Math.max(1, Math.round(ms / 50))
    for (let i = 1; i <= n; i++) { S.knob = Math.round((a + ((v - a) * i) / n) * 2) / 2; bump(); await wait(50) }
  }
  const cap = (n: string, t: string) => { S.cap = [n, t]; bump() }

  async function demo() {
    if (S.busy) return
    reset(); S.busy = true; S.live = Array(8).fill(200)
    cap('1/9', '① 웨이퍼 프로브 테스트: 불량 다이는 패키징 전에 걸러냅니다 (KGD)'); await wait(4200)
    cap('2/9', 'LOT-0041 일반 패키지 투입 → ③ 본딩 리더에 찍기 (200°C, 정상)'); newLot('STD', 'ok'); await wait(1400); scan('bond'); await wait(2600)
    cap('3/9', '④ 파이널 테스트: 오픈/숏 측정 → BIN 1 양품, 서보가 분류'); scan('test'); await wait(3200)
    cap('4/9', '공정 이상 발생: 본딩 온도가 228°C로 상승 → 관리도에 이탈 점'); await knobTo(228, 1800); await wait(2400)
    cap('5/9', 'LOT-0042 (2.5D) 본딩 → 관리 상한 초과, 시스템이 자동 HOLD'); newLot('2.5D', 'ok'); await wait(1400); scan('bond'); await wait(3200)
    cap('6/9', '작업자가 실수로 테스트에 넣어도 → 투입 차단'); scan('test'); await wait(3200)
    cap('7/9', '설비 조치: 온도 200°C 복구. LOT-0043 (2.5D, 칩렛 1개 숏) 투입'); await knobTo(200, 1200); newLot('2.5D', 'short'); await wait(1200); scan('bond'); await wait(2200)
    cap('8/9', '칩렛 하나만 불량이어도 → 2.5D 패키지 전체가 BIN 2로 폐기'); scan('test'); await wait(3800)
    cap('9/9', '⑤ 면접관이 LOT-0042를 조회 → 원인: 본딩 온도 228°C, 자동 HOLD'); S.hand = S.lots[1]; S.tokAt = 'pkg'; bump(); await wait(1200); scan('query'); await wait(5200)
    S.busy = false; cap('END', '불량은 어디서 왔고, 시스템은 어떻게 막았나')
  }

  useEffect(() => {
    // 웨이퍼 프로브: 다이 하나에 60ms
    const probe = setInterval(() => {
      if (S.probe < 0) return
      S.wafer[S.probe] = S.bad[S.probe] ? 'B' : 'G'
      S.probe = S.wafer.indexOf('Q', S.probe + 1)
      bump()
    }, 60)
    // 관리도: 1초마다 현재 온도 기록
    const live = setInterval(() => { S.live.push(S.knob); if (S.live.length > 60) S.live.shift(); bump() }, 1000)
    // OLED 메시지 만료
    const oled = setInterval(() => { if (S.msg && Date.now() > S.msg.until) { S.msg = null; bump() } }, 300)
    return () => { clearInterval(probe); clearInterval(live); clearInterval(oled) }
  }, [S])

  // 처음 열면 진행 중인 라인처럼 보이게 한다 (정상 Lot 하나, HOLD Lot 하나)
  useEffect(() => {
    if (S.lots.length) return
    newLot('STD', 'ok'); scan('bond'); scan('test')
    const l = newLot('2.5D', 'ok'); l.steps.push({ st: 'BOND', t: now(), v: 226, ok: false }); l.state = 'HOLD'
    S.sel = l; S.led = ''; S.msg = null; S.tokAt = 'pkg'; bump()
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [])

  return { S, newLot, pick, setKnob, scan, reset, demo }
}
