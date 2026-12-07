import { useState, type ReactNode } from 'react'
import { useFab } from './fab'
import { useTheme } from './theme'
import { LineSim } from './Line'
import { BUILD, FILES, JSON_SAMPLE, PKGS, SCRIPT, TROUBLE, WIRE } from './data'

const NAV: [string, string][] = [
  ['video', '시연 영상'], ['parts', '구성과 배선'], ['build', '만드는 순서'],
  ['script', '시연 대본'], ['code', '코드 구조'], ['trouble', '문제 해결'],
]

/** `코드`와 **굵게**만 지원하는 아주 작은 변환 */
function rich(s: string) {
  return s.split(/(\*\*[^*]+\*\*|`[^`]+`)/).map((p, i) =>
    p.startsWith('**') ? <b key={i} className="font-semibold">{p.slice(2, -2)}</b>
      : p.startsWith('`') ? <code key={i}>{p.slice(1, -1)}</code> : p)
}

function Section({ id, n, title, children }: { id: string; n: string; title: string; children: ReactNode }) {
  return (
    <section id={id} className="border-t border-fab-rule py-14">
      <div className="mx-auto grid max-w-[1240px] gap-8 px-[max(4vw,16px)] lg:grid-cols-[240px_minmax(0,1fr)]">
        <header>
          <span className="font-mono text-[11px] text-fab-gold">{n}</span>
          <h2 className="mt-1 text-[26px] font-extralight leading-tight tracking-[-.01em]">{title}</h2>
        </header>
        <div className="min-w-0">{children}</div>
      </div>
    </section>
  )
}

function Table({ head, rows, num = [], nw = [] }: { head: string[]; rows: (string | ReactNode)[][]; num?: number[]; nw?: number[] }) {
  return (
    <div className="overflow-x-auto">
      <table className="w-full text-[14px]">
        <thead>
          <tr>{head.map((h, i) => <th key={h} className={`border-b border-fab-dim px-2 py-2 text-left text-[12px] font-normal text-fab-mute ${num.includes(i) ? 'text-right' : ''}`}>{h}</th>)}</tr>
        </thead>
        <tbody>
          {rows.map((r, j) => (
            <tr key={j}>
              {r.map((c, i) => (
                <td key={i} className={`border-b border-fab-rule px-2 py-2.5 align-top ${num.includes(i) ? 'whitespace-nowrap text-right tabular-nums' : ''} ${i === 0 || nw.includes(i) ? 'whitespace-nowrap' : ''}`}>
                  {c}
                </td>
              ))}
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  )
}

const Pre = ({ children }: { children: string }) => (
  <pre className="overflow-x-auto border border-fab-rule bg-fab-panel px-4 py-3 font-mono text-[13px] leading-relaxed text-fab-ink">{children}</pre>
)

export default function App() {
  const api = useFab()
  const { theme, toggle } = useTheme()
  const [copied, setCopied] = useState('복사')
  const copy = async () => {
    try { await navigator.clipboard.writeText(JSON_SAMPLE); setCopied('복사됨') } catch { setCopied('복사 실패') }
    setTimeout(() => setCopied('복사'), 1500)
  }

  return (
    <>
      <header className="mx-auto flex max-w-[1240px] items-center justify-between gap-4 px-[max(4vw,16px)] pb-4 pt-7">
        <span className="font-jura text-[15px] font-medium tracking-[.22em]">AMKOR MINI FAB</span>
        <div className="flex items-center gap-5">
          <span className="hidden font-mono text-[11px] tracking-[.08em] text-fab-mute sm:inline">BACK-END LINE MODEL · ESP32</span>
          <button onClick={toggle} aria-label={theme === 'dark' ? '라이트 모드로 바꾸기' : '다크 모드로 바꾸기'}
            className="flex min-h-8 items-center gap-2 border border-fab-rule px-2.5 font-mono text-[11px] tracking-[.08em] text-fab-mute transition-colors hover:border-fab-gold hover:text-fab-ink">
            <span aria-hidden className="relative h-2.5 w-2.5 overflow-hidden rounded-full border border-current">
              <span className={`absolute inset-y-0 left-0 w-1/2 bg-current transition-transform duration-300 ${theme === 'light' ? 'translate-x-full' : ''}`} />
            </span>
            {theme === 'dark' ? 'LIGHT' : 'DARK'}
          </button>
        </div>
      </header>
      <div className="mx-auto max-w-[1240px] px-[max(4vw,16px)]"><div className="h-px bg-fab-dim" /></div>

      <main>
        <section id="sim" className="mx-auto max-w-[1240px] px-[max(4vw,16px)] pb-14 pt-10">
          <div className="mb-12 grid items-end gap-6 lg:grid-cols-[minmax(0,1fr)_380px]">
            <div>
              <span className="font-mono text-[11px] tracking-[.14em] text-fab-mute">IMPLEMENTATION GUIDE</span>
              <h1 className="mt-3 text-[clamp(34px,4.6vw,60px)] font-extralight leading-[1.12] tracking-[-.02em]">
                불량은 어디서 왔고,<br />시스템은 어떻게 막았나
              </h1>
            </div>
            <p className="text-[15px] text-fab-mute">
              ESP32 하나로 만드는 후공정 라인 모형의 구현 가이드입니다. 아래 라인은 실제 펌웨어와 같은 판정 기준으로 동작하는 시뮬레이터예요.
              <b className="font-normal text-fab-ink"> 자동 시연</b>을 누르거나 직접 Lot을 넣어 보세요.
            </p>
          </div>
          <LineSim api={api} />
        </section>

        <nav aria-label="목차" className="sticky top-0 z-20 border-y border-fab-rule bg-fab-bg/95 backdrop-blur">
          <div className="mx-auto flex max-w-[1240px] gap-6 overflow-x-auto whitespace-nowrap px-[max(4vw,16px)] py-3 text-[14px]">
            {NAV.map(([id, t], i) => (
              <a key={id} href={'#' + id} className="flex-none text-fab-mute no-underline transition-colors hover:text-fab-ink">
                <span className="mr-1.5 font-mono text-[11px] text-fab-dim">{String(i + 1).padStart(2, '0')}</span>{t}
              </a>
            ))}
          </div>
        </nav>

        <Section id="video" n="01" title="시연 영상">
          <div className="grid gap-8 md:grid-cols-[minmax(0,1fr)_minmax(0,1.3fr)]">
            <div className="text-[15px]">
              <p>위 시뮬레이터의 <b className="font-semibold">자동 시연</b>을 녹화한 영상입니다. 실제 하드웨어 촬영본이 아니라 <b className="font-semibold">동작 흐름을 미리 보여주는 시뮬레이션</b>이에요.</p>
              <p className="mt-3">팀원들이 "무엇을 만들 것인가"를 같은 그림으로 이해하는 용도로 쓰고, 실물 영상은 D11~12에 직접 찍어 이 자리를 바꾸세요.</p>
              <p className="mt-3 text-[13px] text-fab-mute">재생이 안 되면 저장소의 <code>docs/demo.mp4</code>를 내려받아 보세요.</p>
            </div>
            <video src="demo.mp4" controls muted playsInline preload="metadata" className="block w-full border border-fab-rule bg-black" />
          </div>
        </Section>

        <Section id="parts" n="02" title="구성과 배선: ESP32 하나에 모두 연결">
          <p className="mb-6 text-[15px] text-fab-mute">납땜 없이 브레드보드와 점퍼선으로만 연결합니다. 핀 번호는 <code>firmware/osat_line/config.h</code>와 같고, 보드를 바꾸면 그 파일만 고치면 됩니다.</p>
          <Table head={['부품', '부품 쪽 핀', 'ESP32 GPIO', '전원', '주의']} rows={WIRE} />
          <div className="mt-10 grid gap-10 xl:grid-cols-2">
            <div>
              <h3 className="mb-3 text-[17px] font-light">오픈/숏 측정 회로</h3>
              <Pre>{`3.3V ── [기준 저항 10kΩ] ──┬── GPIO35 (ADC)
                            │
                      [패키지 리드 2개]
                            │
                           GND`}</Pre>
              <p className="mt-3 text-[13px] text-fab-mute">측정 전압 = 3.3V × R / (R + 10kΩ). 양품 10kΩ ≈ 1650mV, 숏 ≈ 0mV, 오픈 ≈ 3100mV 이상.</p>
            </div>
            <div>
              <h3 className="mb-3 text-[17px] font-light">패키지 만들기</h3>
              <Table head={['종류', '속에 넣는 것', '예상 전압', 'Bin']} rows={PKGS} num={[2]} nw={[3]} />
            </div>
          </div>
        </Section>

        <Section id="build" n="03" title="만드는 순서: 모듈을 하나씩 살리고 마지막에 합친다">
          <p className="mb-2 text-[15px]">4명이 ESP32를 하나씩 들고 자기 모듈만 먼저 살립니다. 모듈이 혼자 동작해야 합칠 때 문제가 어디서 생겼는지 바로 보여요.</p>
          <p className="mb-8 text-[13px] text-fab-mute">일정 기준: D1~2 준비, D3~7 모듈, D8~10 통합(D10 기능 동결), D11~12 외관·촬영, D13~14 리허설.</p>
          <ol className="grid gap-x-10 gap-y-8 md:grid-cols-2">
            {BUILD.map((b, i) => (
              <li key={b.title} className="grid grid-cols-[40px_minmax(0,1fr)] gap-3 border-t border-fab-rule pt-4">
                <span className="font-mono text-[22px] font-light leading-none text-fab-gold">{String(i + 1).padStart(2, '0')}</span>
                <div>
                  <h3 className="text-[16px]">{b.title} <span className="ml-1 font-mono text-[11px] text-fab-mute">{b.who}</span></h3>
                  <ul className="mt-2 grid gap-1.5 text-[14px] text-fab-ink/85">
                    {b.items.map((t, k) => <li key={k} className="relative pl-4 before:absolute before:left-0 before:top-[.7em] before:h-px before:w-2 before:bg-fab-dim">{rich(t)}</li>)}
                  </ul>
                </div>
              </li>
            ))}
          </ol>
        </Section>

        <Section id="script" n="04" title="시연 대본: 3분, 불량 하나를 끝까지 따라간다">
          <Table head={['시간', '손에 든 것 / 조작', '보여줄 것', '말할 것']}
            rows={SCRIPT.map(r => [<span className="font-mono text-[12px] text-fab-mute">{r[0]}</span>, r[1], r[2], r[3]])} />
          <p className="mt-4 text-[13px] text-fab-mute">말할 문장 전체와 역할별 자기소개는 저장소의 <code>docs/script.md</code>에 있습니다.</p>
        </Section>

        <Section id="code" n="05" title="코드 구조: 모듈마다 파일 하나">
          <div className="grid gap-10 xl:grid-cols-[minmax(0,.8fr)_minmax(0,1.2fr)]">
            <div className="text-[15px]">
              <p>각 모듈은 <code>xxxSetup()</code>과 <code>xxxLoop()</code>만 밖으로 내놓고, 메인 <code>osat_line.ino</code>가 순서대로 부릅니다. 판정 기준과 핀은 전부 <code>config.h</code> 한 곳에 있어요.</p>
              <p className="mt-3 text-fab-mute">코드: 저장소 <code>firmware/osat_line/</code></p>
            </div>
            <Table head={['파일', '담당', '하는 일']} rows={FILES.map(r => [<code>{r[0]}</code>, <span className="font-mono text-[12px] text-fab-mute">{r[1]}</span>, r[2]])} />
          </div>
          <div className="mt-10">
            <div className="mb-3 flex items-baseline justify-between gap-4">
              <h3 className="text-[17px] font-light">Lot 하나의 데이터 <span className="text-[13px] text-fab-mute">(대시보드 <code>/api/state</code>의 일부)</span></h3>
              <button onClick={copy} className="min-h-8 border border-fab-rule px-3 text-[13px] hover:border-fab-gold">{copied}</button>
            </div>
            <Pre>{JSON_SAMPLE}</Pre>
          </div>
        </Section>

        <Section id="trouble" n="06" title="문제 해결">
          <Table head={['증상', '먼저 볼 것']} rows={TROUBLE} />
        </Section>
      </main>

      <footer className="border-t border-fab-rule">
        <div className="mx-auto flex max-w-[1240px] flex-wrap justify-between gap-2 px-[max(4vw,16px)] py-8 text-[13px] text-fab-mute">
          <span>시뮬레이터의 판정 기준은 펌웨어 <code>config.h</code>와 같습니다. 실제 ADC 값은 보드마다 달라 측정 후 조정이 필요합니다.</span>
          <span className="font-mono text-[11px] tracking-[.08em]">WAFER → PACKAGE → BOND → TEST → TRACE</span>
        </div>
      </footer>
    </>
  )
}
