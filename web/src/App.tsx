import { useState, type ReactNode } from 'react'
import { useFab } from './fab'
import { useTheme } from './theme'
import { LineSim } from './Line'
import { BUILD, FILES, SERIAL_SAMPLE, PKGS, SCRIPT, TROUBLE, WIRE } from './data'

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

function Section({ id, title, children }: { id: string; title: string; children: ReactNode }) {
  return (
    <section id={id} className="border-t border-fab-rule py-12">
      <div className="mx-auto max-w-[1240px] px-[max(4vw,16px)]">
        <h2 className="mb-6 text-[22px] font-semibold leading-tight">{title}</h2>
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
    try { await navigator.clipboard.writeText(SERIAL_SAMPLE); setCopied('복사됨') } catch { setCopied('복사 실패') }
    setTimeout(() => setCopied('복사'), 1500)
  }

  return (
    <>
      <header className="mx-auto flex max-w-[1240px] items-center justify-between gap-4 px-[max(4vw,16px)] pb-4 pt-7">
        <span className="text-[15px] font-semibold">Amkor Mini Fab</span>
        <div className="flex items-center gap-5">
          <span className="hidden text-[13px] text-fab-mute sm:inline">4인 팀 · Arduino Uno 후공정 라인 모형</span>
          <button onClick={toggle} aria-label={theme === 'dark' ? '라이트 모드로 바꾸기' : '다크 모드로 바꾸기'}
            className="min-h-8 border border-fab-rule px-3 text-[13px] text-fab-mute hover:border-fab-ink hover:text-fab-ink">
            {theme === 'dark' ? '라이트 모드' : '다크 모드'}
          </button>
        </div>
      </header>
      <div className="mx-auto max-w-[1240px] px-[max(4vw,16px)]"><div className="h-px bg-fab-dim" /></div>

      <main>
        <section id="sim" className="mx-auto max-w-[1240px] px-[max(4vw,16px)] pb-14 pt-10">
          <div className="mb-12 grid items-end gap-6 lg:grid-cols-[minmax(0,1fr)_380px]">
            <div>
              <h1 className="text-[clamp(28px,3.4vw,40px)] font-semibold leading-tight">Mini Fab 구현 가이드</h1>
              <p className="mt-2 text-[17px]">발표 주제: 불량은 어디서 왔고, 시스템은 어떻게 막았나</p>
            </div>
            <p className="text-[15px] text-fab-mute">
              Arduino Uno 하나로 만드는 후공정 라인 모형의 구현 가이드입니다. 아래 라인은 실제 펌웨어와 같은 판정 기준으로 동작하는 시뮬레이터예요.
              <b className="font-normal text-fab-ink"> 자동 시연</b>을 누르거나 직접 Lot을 넣어 보세요.
            </p>
          </div>
          <LineSim api={api} />
        </section>

        <nav aria-label="목차" className="sticky top-0 z-20 border-y border-fab-rule bg-fab-bg">
          <div className="mx-auto flex max-w-[1240px] gap-6 overflow-x-auto whitespace-nowrap px-[max(4vw,16px)] py-3 text-[14px]">
            {NAV.map(([id, t]) => (
              <a key={id} href={'#' + id} className="flex-none text-fab-mute no-underline hover:text-fab-ink">{t}</a>
            ))}
          </div>
        </nav>

        <Section id="video" title="시연 영상">
          <div className="grid gap-8 md:grid-cols-[minmax(0,1fr)_minmax(0,1.3fr)]">
            <div className="text-[15px]">
              <p>위 시뮬레이터의 <b className="font-semibold">자동 시연</b>을 녹화한 영상입니다. 실제 하드웨어 촬영본이 아니라 <b className="font-semibold">동작 흐름을 미리 보여주는 시뮬레이션</b>이에요.</p>
              <p className="mt-3">팀원들이 "무엇을 만들 것인가"를 같은 그림으로 이해하는 용도로 쓰고, 실물 영상은 D11~12에 직접 찍어 이 자리를 바꾸세요.</p>
              <p className="mt-3 text-[13px] text-fab-mute">재생이 안 되면 저장소의 <code>docs/demo.mp4</code>를 내려받아 보세요.</p>
            </div>
            <video src="demo.mp4" controls muted playsInline preload="metadata" className="block w-full border border-fab-rule bg-black" />
          </div>
        </Section>

        <Section id="parts" title="구성과 배선">
          <p className="mb-6 text-[15px] text-fab-mute">우노 하나에 모두 연결합니다. 납땜 없이 브레드보드와 점퍼선으로만 연결합니다. 핀 번호는 <code>firmware/osat_line/config.h</code>와 같고, 보드를 바꾸면 그 파일만 고치면 됩니다.</p>
          <Table head={['부품', '부품 쪽 핀', '우노 핀', '전원', '주의']} rows={WIRE} />
          <p className="mt-3 text-[13px] text-fab-mute">5V 어댑터는 우노 DC 잭(7~12V용)에 꽂지 말고 브레드보드 전원 줄에 연결하고, 우노는 노트북 USB로 켭니다. GND는 모두 공통. RC522는 3.3V 부품이라 전원은 3.3V 강압 모듈에서, 우노 쪽 신호는 레벨 변환 모듈을 거쳐 넣습니다.</p>
          <div className="mt-10 grid gap-10 xl:grid-cols-2">
            <div>
              <h3 className="mb-3 text-[16px] font-semibold">오픈/숏 측정 회로</h3>
              <Pre>{`5V ── [기준 저항 10kΩ] ──┬── A1 (아날로그 입력)
                          │
                    [패키지 리드 2개]
                          │
                         GND`}</Pre>
              <p className="mt-3 text-[13px] text-fab-mute">측정 전압 = 5V × R / (R + 10kΩ). 양품 10kΩ ≈ 2500mV, 숏 ≈ 0mV, 오픈 ≈ 5000mV.</p>
            </div>
            <div>
              <h3 className="mb-3 text-[16px] font-semibold">패키지 만들기</h3>
              <Table head={['종류', '속에 넣는 것', '예상 전압', 'Bin']} rows={PKGS} num={[2]} nw={[3]} />
            </div>
          </div>
        </Section>

        <Section id="build" title="만드는 순서">
          <p className="mb-2 text-[15px]">우노 2대 이상으로 나눠 각자 자기 모듈만 먼저 살립니다. 모듈이 혼자 동작해야 합칠 때 문제가 어디서 생겼는지 바로 보여요.</p>
          <p className="mb-8 text-[13px] text-fab-mute">일정 기준: D1~2 준비, D3~7 모듈, D8~10 통합(D10 기능 동결), D11~12 외관·촬영, D13~14 리허설.</p>
          <ol className="grid gap-x-10 gap-y-8 md:grid-cols-2">
            {BUILD.map((b, i) => (
              <li key={b.title} className="grid grid-cols-[24px_minmax(0,1fr)] gap-2 border-t border-fab-rule pt-4">
                <span className="text-[16px] text-fab-mute">{i + 1}.</span>
                <div>
                  <h3 className="text-[16px] font-semibold">{b.title} <span className="ml-1 text-[13px] font-normal text-fab-mute">담당 {b.who}</span></h3>
                  <ul className="mt-2 grid gap-1.5 text-[14px] text-fab-ink/85">
                    {b.items.map((t, k) => <li key={k} className="ml-4 list-disc">{rich(t)}</li>)}
                  </ul>
                </div>
              </li>
            ))}
          </ol>
        </Section>

        <Section id="script" title="시연 대본 (3분)">
          <Table head={['시간', '손에 든 것 / 조작', '보여줄 것', '말할 것']}
            rows={SCRIPT.map(r => [<span className="font-mono text-[12px] text-fab-mute">{r[0]}</span>, r[1], r[2], r[3]])} />
          <p className="mt-4 text-[13px] text-fab-mute">말할 문장 전체와 역할별 자기소개는 저장소의 <code>docs/script.md</code>에 있습니다.</p>
        </Section>

        <Section id="code" title="코드 구조">
          <div className="grid gap-10 xl:grid-cols-[minmax(0,.8fr)_minmax(0,1.2fr)]">
            <div className="text-[15px]">
              <p>모듈마다 파일이 하나씩 있습니다. 각 모듈은 <code>xxxSetup()</code>과 <code>xxxLoop()</code>만 밖으로 내놓고, 메인 <code>osat_line.ino</code>가 순서대로 부릅니다. 판정 기준과 핀은 전부 <code>config.h</code> 한 곳에 있어요.</p>
              <p className="mt-3 text-fab-mute">코드: 저장소 <code>firmware/osat_line/</code></p>
            </div>
            <Table head={['파일', '담당', '하는 일']} rows={FILES.map(r => [<code>{r[0]}</code>, <span className="font-mono text-[12px] text-fab-mute">{r[1]}</span>, r[2]])} />
          </div>
          <div className="mt-10">
            <div className="mb-3 flex items-baseline justify-between gap-4">
              <h3 className="text-[16px] font-semibold">이력 조회 때 시리얼 모니터 출력 <span className="text-[13px] text-fab-mute">(OLED에는 위 두 번째·세 번째 줄만)</span></h3>
              <button onClick={copy} className="min-h-8 border border-fab-rule px-3 text-[13px] hover:border-fab-ink">{copied}</button>
            </div>
            <Pre>{SERIAL_SAMPLE}</Pre>
          </div>
        </Section>

        <Section id="trouble" title="문제 해결">
          <Table head={['증상', '먼저 볼 것']} rows={TROUBLE} />
        </Section>
      </main>

      <footer className="border-t border-fab-rule">
        <div className="mx-auto flex max-w-[1240px] flex-wrap justify-between gap-2 px-[max(4vw,16px)] py-8 text-[13px] text-fab-mute">
          <span>시뮬레이터의 판정 기준은 펌웨어 <code>config.h</code>와 같습니다. 실제 ADC 값은 보드마다 달라 측정 후 조정이 필요합니다.</span>
        </div>
      </footer>
    </>
  )
}
