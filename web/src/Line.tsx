// 위쪽: 다섯 스테이션 라인, 조작반, 대시보드
import { useEffect, useLayoutEffect, useRef, useState, type ButtonHTMLAttributes, type ReactNode } from 'react'
import * as Slider from '@radix-ui/react-slider'
import * as Toggle from '@radix-ui/react-toggle-group'
import {
  ANG, KMAX, KMIN, LCL, STEP_KO, TGT, UCL, inSpec, kgd, lastStep, reasonKo,
  type Defect, type Fab, type Lot, type LotType, type Spot, type State, type useFab,
} from './fab'

type Api = ReturnType<typeof useFab>
const cx = (...c: (string | false | null | undefined)[]) => c.filter(Boolean).join(' ')
const C = { red: 'rgb(var(--fab-red))', ink: 'rgb(var(--fab-ink))', dim: 'rgb(var(--fab-dim))', mute: 'rgb(var(--fab-mute))', gold: 'rgb(var(--fab-gold))', rule: 'rgb(var(--fab-rule))', bg: 'rgb(var(--fab-bg))' }
const pct = (v: number) => ((v - KMIN) / (KMAX - KMIN)) * 100

/* ---------- 작은 부품 ---------- */

export function Tag({ s }: { s: State }) {
  const c = s === 'FAIL' ? 'bg-fab-red text-fab-bg border-fab-red'
    : s === 'HOLD' ? 'text-fab-red border-fab-red'
    : s === 'PASS' ? 'text-fab-ink border-fab-ink/60' : 'text-fab-mute border-fab-rule'
  return <span className={cx('inline-block border px-1.5 font-mono text-[11px] leading-[18px] tracking-wider', c)}>{s}</span>
}

function Label({ n, children }: { n: string; children: ReactNode }) {
  return (
    <div className="flex items-baseline gap-2 whitespace-nowrap">
      <span className="font-mono text-[11px] text-fab-mute">{n}</span>
      <h3 className="text-[15px] font-normal">{children}</h3>
    </div>
  )
}

function Pad({ id, label, hit, tall, padRef }: { id: string; label: string; hit: boolean; tall?: boolean; padRef: (el: HTMLDivElement | null) => void }) {
  return (
    <div id={id} ref={padRef}
      className={cx('grid place-items-center border border-dashed font-mono text-[11px] tracking-wider transition-colors duration-300',
        tall ? 'h-16' : 'h-8', hit ? 'border-fab-gold bg-fab-gold/15 text-fab-ink' : 'border-fab-dim text-fab-mute')}>
      {label}
    </div>
  )
}

function Wafer({ S }: { S: Fab }) {
  const { tot, good } = kgd(S)
  return (
    <>
      <div className="mx-auto grid aspect-square w-full max-w-[150px] grid-cols-8 gap-[2px]" aria-label="웨이퍼 맵">
        {S.wafer.map((d, i) => (
          <i key={i} className={cx(
            i === S.probe ? 'bg-fab-gold' : d === 'Q' ? 'bg-fab-rule' : d === 'G' ? 'bg-fab-ink/60' : d === 'B' ? 'bg-fab-red' : '',
          )} />
        ))}
      </div>
      <small className="font-mono text-[11px] text-fab-mute">
        {S.probe >= 0 ? 'PROBING… ' : ''}KGD {good} / {tot}{S.probe < 0 ? ` · ${Math.round((good / tot) * 100)}%` : ''}
      </small>
    </>
  )
}

function Pkg({ l }: { l: Lot | null }) {
  if (!l) {
    return (
      <>
        <svg viewBox="0 0 160 96" className="block w-full"><rect x="30" y="18" width="100" height="60" fill="none" stroke={C.dim} strokeDasharray="4 4" /></svg>
        <small className="text-[13px] text-fab-mute">트레이 없음</small>
      </>
    )
  }
  const tested = l.bin > 0, bad = l.state === 'FAIL'
  const dc = (i: number) => (!tested ? '#4a4f57' : bad && (l.type === 'STD' || i === 1) ? '#e0475a' : '#e9e7e2')
  return (
    <>
      <svg viewBox="0 0 160 96" className="block w-full">
        {[0, 1, 2, 3, 4].map(k => (
          <g key={k} fill={C.gold}><rect x="14" y={24 + k * 11} width="18" height="4" /><rect x="128" y={24 + k * 11} width="18" height="4" /></g>
        ))}
        <rect x="28" y="12" width="104" height="72" fill="#060708" stroke={C.rule} />
        {l.type === 'STD'
          ? <rect x="62" y="32" width="36" height="36" fill={dc(0)} />
          : <><rect x="38" y="60" width="84" height="8" fill="#3a3226" />{[0, 1, 2].map(i => <rect key={i} x={42 + i * 27} y="32" width="22" height="24" fill={dc(i)} />)}</>}
        <text x="80" y="25" textAnchor="middle" fill="#8d929a" style={{ font: '500 8px "DM Mono",monospace' }}>{l.name}</text>
      </svg>
      <small className="text-[13px] text-fab-mute">{l.type === 'STD' ? '일반 · 다이 1개' : '2.5D · 칩렛 3개 + 인터포저'}{tested ? ` · BIN ${l.bin}` : ''}</small>
    </>
  )
}

function Arm({ S }: { S: Fab }) {
  return (
    <>
      <svg viewBox="0 0 160 74" className="block w-full">
        {[1, 2, 3].map(b => {
          const a = ((90 - ANG[b]) * Math.PI) / 180, x = 80 - Math.sin(a) * 52, y = 14 + Math.cos(a) * 52
          return <circle key={b} cx={x.toFixed(1)} cy={y.toFixed(1)} r="4.5" fill={b === 3 ? C.red : 'none'} stroke={b === 1 ? C.ink : C.red} strokeWidth="1.5" />
        })}
        <g style={{ transformOrigin: '80px 14px', transform: `rotate(${90 - S.arm}deg)`, transition: 'transform .45s' }}>
          <rect x="78" y="12" width="4" height="44" fill={C.gold} />
        </g>
        <circle cx="80" cy="14" r="7" fill={C.bg} stroke={C.mute} />
      </svg>
      <div className="grid grid-cols-3 text-center font-mono text-[11px] leading-tight text-fab-mute">
        {[['BIN 1', '양품'], ['BIN 2', '값 이탈'], ['BIN 3', '오픈/숏']].map(([b, k], i) => (
          <div key={b}><b className={cx('block text-[17px] font-normal', i ? 'text-fab-red' : 'text-fab-ink')}>{S.bins[i + 1]}</b>{b}<br /><span className="font-sans">{k}</span></div>
        ))}
      </div>
    </>
  )
}

/* ---------- 관리도 ---------- */

function Spc({ live }: { live: number[] }) {
  const box = useRef<HTMLDivElement>(null)
  const [W, setW] = useState(0)
  useEffect(() => {
    const ro = new ResizeObserver(e => setW(e[0].contentRect.width))
    if (box.current) ro.observe(box.current)
    return () => ro.disconnect()
  }, [])
  const H = 180, L = 4, R = W < 520 ? 64 : 76, tp = 10, bt = 10
  const y = (v: number) => tp + (1 - (v - 160) / 80) * (H - tp - bt)
  const x = (i: number) => L + (i * (W - L - R)) / 59
  const pts = live.map(v => Math.max(160, Math.min(240, v))), off = 60 - pts.length
  return (
    <div ref={box} className="h-[180px]">
      {W > 0 && (
        <svg width={W} height={H} className="block">
          {([[UCL, C.red, 'UCL'], [TGT, C.dim, 'TGT'], [LCL, C.red, 'LCL']] as const).map(([v, c, n]) => (
            <g key={n}>
              <line x1={L} x2={W - R} y1={y(v)} y2={y(v)} stroke={c} strokeDasharray="3 5" strokeWidth="1" />
              <text x={W - R + 8} y={y(v) + 4} fill={c === C.dim ? C.mute : c} style={{ font: '11px "DM Mono",monospace' }}>{n} {v}</text>
            </g>
          ))}
          {pts.length > 1 && <polyline points={pts.map((v, i) => `${x(i + off).toFixed(1)},${y(v).toFixed(1)}`).join(' ')} fill="none" stroke={C.ink} strokeWidth="1.5" strokeLinejoin="round" />}
          {pts.map((v, i) => (!inSpec(v) ? <circle key={i} cx={x(i + off)} cy={y(v)} r="3.5" fill={C.red} /> : null))}
        </svg>
      )}
    </div>
  )
}

/* ---------- 버튼 ---------- */

function Btn({ pri, className, ...p }: ButtonHTMLAttributes<HTMLButtonElement> & { pri?: boolean }) {
  return (
    <button {...p}
      className={cx('min-h-11 border px-3 text-[14px] transition-colors disabled:cursor-default disabled:opacity-40',
        pri ? 'border-fab-ink bg-fab-ink text-fab-bg hover:opacity-85' : 'border-fab-rule bg-transparent text-fab-ink hover:border-fab-gold',
        className)} />
  )
}

function Seg<T extends string>({ value, onChange, items, label, disabled }: { value: T; onChange: (v: T) => void; items: [T, string][]; label: string; disabled: boolean }) {
  return (
    <Toggle.Root type="single" value={value} onValueChange={v => v && onChange(v as T)} aria-label={label} disabled={disabled}
      className="flex border border-fab-rule">
      {items.map(([v, t]) => (
        <Toggle.Item key={v} value={v}
          className="min-h-10 flex-1 px-2 text-[13px] text-fab-mute transition-colors hover:text-fab-ink disabled:opacity-40 data-[state=on]:bg-fab-rule data-[state=on]:text-fab-ink">
          {t}
        </Toggle.Item>
      ))}
    </Toggle.Root>
  )
}

function Box({ title, children, className }: { title: string; children: ReactNode; className?: string }) {
  return (
    <div className={cx('border-t border-fab-rule pt-3', className)}>
      <h4 className="mb-2 text-[12px] font-normal text-fab-mute">{title}</h4>
      {children}
    </div>
  )
}

/* ---------- 화면 ---------- */

export function LineSim({ api }: { api: Api }) {
  const { S } = api
  const [type, setType] = useState<LotType>('STD')
  const [defect, setDefect] = useState<Defect>('ok')
  const line = useRef<HTMLDivElement>(null)
  const tok = useRef<HTMLDivElement>(null)
  const spots = useRef<Partial<Record<Spot, HTMLElement | null>>>({})
  const ok = inSpec(S.knob)
  const { tot, good } = kgd(S)
  const oledMsg = S.msg && Date.now() < S.msg.until ? S.msg : null

  // 손에 든 트레이(Lot)를 지금 스테이션 위에 놓는다
  const place = () => {
    const t = tok.current, a = line.current, el = spots.current[S.tokAt]
    if (!t || !a || !el) return
    if (!S.hand) { t.style.opacity = '0'; return }
    const r1 = a.getBoundingClientRect(), r2 = el.getBoundingClientRect()
    t.style.left = `${r2.left - r1.left + r2.width / 2}px`
    t.style.top = `${r2.top - r1.top + r2.height / 2}px`
    t.style.opacity = S.tokAt === 'pkg' ? '0' : '1'
  }
  useLayoutEffect(place)
  useEffect(() => { window.addEventListener('resize', place); return () => window.removeEventListener('resize', place) })

  const stations: { n: string; title: string; body: ReactNode }[] = [
    { n: '01', title: '웨이퍼 맵', body: <Wafer S={S} /> },
    { n: '02', title: '칩렛 패키징', body: <div ref={el => { spots.current.pkg = el }}><Pkg l={S.hand} /></div> },
    {
      n: '03', title: '본딩 + 자동 홀드',
      body: <>
        <span className={cx('whitespace-nowrap text-[28px] font-extralight leading-none tabular-nums', !ok && 'text-fab-red')}>{S.knob.toFixed(1)}°C</span>
        <div className="relative mt-1 h-[3px] bg-fab-rule">
          <div className="absolute inset-y-0 bg-fab-ink/40" style={{ left: `${pct(LCL)}%`, width: `${pct(UCL) - pct(LCL)}%` }} />
          <div className={cx('absolute -top-2 h-[19px] w-[2px] -translate-x-1/2 transition-[left] duration-200', ok ? 'bg-fab-ink' : 'bg-fab-red')} style={{ left: `${pct(S.knob)}%` }} />
        </div>
        <small className="font-mono text-[11px] text-fab-mute">SPEC {LCL}–{UCL}°C</small>
        <Pad id="pad-bond" label="BOND READER" hit={S.flash === 'bond'} padRef={el => { spots.current.bond = el }} />
      </>,
    },
    { n: '04', title: '파이널 테스트', body: <><Arm S={S} /><Pad id="pad-test" label="TEST READER" hit={S.flash === 'test'} padRef={el => { spots.current.test = el }} /></> },
    {
      n: '05', title: '이력 조회',
      body: <>
        <small className="text-[13px] leading-snug text-fab-mute">불량 Lot을 찍으면 대시보드에 원인이 뜹니다. 면접관이 직접 찍는 곳.</small>
        <Pad id="pad-query" label="QUERY READER" tall hit={S.flash === 'query'} padRef={el => { spots.current.query = el }} />
      </>,
    },
  ]

  const sel = S.sel
  const badBond = sel?.steps.find(s => s.st === 'BOND' && !s.ok)

  return (
    <>
      {/* 라인 */}
      <div ref={line} id="line" className="relative">
        <div aria-hidden className="absolute left-0 right-0 top-[7px] hidden h-px bg-fab-gold/60 lg:block" />
        <div className="grid grid-cols-2 gap-x-6 gap-y-8 sm:grid-cols-3 lg:grid-cols-5">
          {stations.map(s => (
            <section key={s.n} id={'s-' + s.n} className={cx('relative flex flex-col gap-3', s.n === '05' && 'col-span-2 sm:col-span-1')}>
              <span aria-hidden className="relative z-[1] block h-[15px] w-[15px] border border-fab-gold bg-fab-bg" />
              <Label n={s.n}>{s.title}</Label>
              {s.body}
            </section>
          ))}
        </div>
        <div ref={tok} aria-hidden
          className="pointer-events-none absolute left-0 top-0 z-10 -ml-[30px] -mt-3 h-6 w-[60px] border-b-2 border-fab-gold bg-fab-ink text-center font-mono text-[10px] leading-6 text-fab-bg opacity-0 transition-[left,top] duration-500 ease-out">
          {S.hand?.name}
        </div>
      </div>

      {/* 자막 */}
      <div aria-live="polite" className="mt-8 flex min-h-12 items-center gap-4 border-y border-fab-rule py-3">
        <span className={cx('w-12 shrink-0 font-mono text-[12px]', S.cap[0] === 'END' ? 'text-fab-gold' : 'text-fab-mute')}>{S.cap[0]}</span>
        <p className="text-[15px]">{S.cap[1]}</p>
      </div>

      {/* 조작반 + 대시보드 */}
      <div className="mt-8 grid gap-10 lg:grid-cols-[320px_minmax(0,1fr)]">
        <div className="flex flex-col gap-5">
          <div className="min-h-[104px] border-[6px] border-[#1b1d20] bg-black px-3 py-2.5 font-mono text-[13px] leading-snug text-[#f2f2ee]">
            {oledMsg
              ? <><div className="my-1 text-[22px] leading-tight">{oledMsg.a}</div><div>{oledMsg.b}</div></>
              : <><div>BOND (SPEC {LCL}-{UCL})</div><div className="my-1 text-[22px] leading-tight">{S.knob.toFixed(1)}C {ok ? 'OK' : 'OUT'}</div><div>KGD {good}/{tot}</div></>}
          </div>
          <div className="flex items-center gap-3 font-mono text-[11px] text-fab-mute">
            {(['r', 'y', 'g'] as const).map(k => (
              <i key={k} className="h-3 w-3 rounded-full transition-all"
                style={S.led === k ? { background: k === 'r' ? '#ff5d63' : k === 'y' ? '#f2b632' : '#45c07a', boxShadow: `0 0 10px ${k === 'r' ? '#ff5d63' : k === 'y' ? '#f2b632' : '#45c07a'}` } : { background: C.rule }} />
            ))}
            <span>STATUS LED</span>
          </div>

          <Box title="Lot 투입">
            <div className="flex flex-col gap-2">
              <Seg label="패키지 종류" value={type} onChange={setType} disabled={S.busy} items={[['STD', '일반 패키지'], ['2.5D', '2.5D 칩렛']]} />
              <Seg label="숨은 불량" value={defect} onChange={setDefect} disabled={S.busy}
                items={[['ok', '정상'], ['open', type === '2.5D' ? '칩렛 1개 오픈' : '오픈'], ['short', type === '2.5D' ? '칩렛 1개 숏' : '숏']]} />
              <Btn disabled={S.busy} onClick={() => api.newLot(type, defect)}>새 Lot 투입</Btn>
              <p className="text-[13px] text-fab-mute">손에 든 트레이: {S.hand ? `${S.hand.name} (${S.hand.type === 'STD' ? '일반' : '2.5D'})` : '없음 (Lot 목록에서 행을 누르면 집습니다)'}</p>
            </div>
          </Box>

          <Box title="NFC 리더에 찍기">
            <div className="grid grid-cols-3 gap-2">
              <Btn disabled={S.busy} onClick={() => api.scan('bond')}>③ 본딩</Btn>
              <Btn disabled={S.busy} onClick={() => api.scan('test')}>④ 테스트</Btn>
              <Btn disabled={S.busy} onClick={() => api.scan('query')}>⑤ 조회</Btn>
            </div>
          </Box>

          <Box title="본딩 온도 노브">
            <Slider.Root min={150} max={250} step={0.5} value={[S.knob]} onValueChange={v => api.setKnob(v[0])} disabled={S.busy}
              aria-label="본딩 온도" className="relative flex h-8 w-full touch-none select-none items-center data-[disabled]:opacity-40">
              <Slider.Track className="relative h-px grow bg-fab-dim">
                <div className="absolute -top-px h-[3px] bg-fab-ink/40" style={{ left: `${pct(LCL)}%`, width: `${pct(UCL) - pct(LCL)}%` }} />
              </Slider.Track>
              <Slider.Thumb className={cx('block h-5 w-2.5 border', ok ? 'border-fab-ink bg-fab-ink' : 'border-fab-red bg-fab-red')} />
            </Slider.Root>
          </Box>

          <div className="grid grid-cols-2 gap-2">
            <Btn pri disabled={S.busy} onClick={api.demo}>자동 시연 ▶</Btn>
            <Btn disabled={S.busy} onClick={api.reset}>리셋 (새 웨이퍼)</Btn>
          </div>
        </div>

        <div className="grid content-start gap-8 md:grid-cols-2">
          <Box title="③ 본딩 온도 관리도 · 최근 60초" className="md:col-span-2"><Spc live={S.live} /></Box>

          <Box title="Lot 목록">
            <div className="overflow-x-auto">
              <table className="w-full text-[13px]">
                <thead><tr className="text-left text-[12px] text-fab-mute">{['Lot', '종류', '상태', 'Bin', '본딩', '테스트'].map(h => <th key={h} className="border-b border-fab-rule px-1.5 py-1.5 font-normal">{h}</th>)}</tr></thead>
                <tbody>
                  {S.lots.length ? S.lots.map(l => {
                    const b = lastStep(l, 'BOND'), t = lastStep(l, 'TEST')
                    return (
                      <tr key={l.name} tabIndex={0} onClick={() => api.pick(l)} onKeyDown={e => e.key === 'Enter' && api.pick(l)}
                        className={cx('cursor-pointer hover:bg-fab-panel', l === S.hand && 'bg-fab-panel')}>
                        <td className={cx('whitespace-nowrap border-b border-fab-rule px-1.5 py-1.5 font-mono text-[12px]', l === S.hand && 'shadow-[inset_2px_0_rgb(var(--fab-gold))]')}>{l.name}</td>
                        <td className="border-b border-fab-rule px-1.5 font-mono text-[12px] text-fab-mute">{l.type}</td>
                        <td className="border-b border-fab-rule px-1.5"><Tag s={l.state} /></td>
                        <td className="border-b border-fab-rule px-1.5 text-right tabular-nums">{l.bin || '–'}</td>
                        <td className={cx('whitespace-nowrap border-b border-fab-rule px-1.5 text-right tabular-nums', b && !b.ok && 'text-fab-red')}>{b ? b.v.toFixed(1) + '°C' : '–'}</td>
                        <td className="whitespace-nowrap border-b border-fab-rule px-1.5 text-right">{t ? reasonKo(t.v) : '–'}</td>
                      </tr>
                    )
                  }) : <tr><td colSpan={6} className="py-3 text-fab-mute">아직 투입한 Lot이 없습니다.</td></tr>}
                </tbody>
              </table>
            </div>
          </Box>

          <Box title="⑤ 선택한 Lot 이력">
            {!sel ? <p className="text-[14px] text-fab-mute">조회 리더에 트레이를 찍으면 이력과 원인이 나타납니다.</p> : (
              <div>
                <p className="mb-2 flex items-center gap-2 text-[14px]"><span className="font-mono">{sel.name}</span><span className="text-fab-mute">{sel.type === 'STD' ? '일반 패키지' : '2.5D 칩렛 패키지'}</span><Tag s={sel.state} /></p>
                <table className="w-full text-[13px]"><tbody>
                  {sel.steps.map((s, i) => (
                    <tr key={i}>
                      <td className="whitespace-nowrap border-b border-fab-rule py-1.5 pr-2 font-mono text-[12px] text-fab-mute">T+{s.t}s</td>
                      <td className="border-b border-fab-rule pr-2">{STEP_KO[s.st]}</td>
                      <td className="whitespace-nowrap border-b border-fab-rule pr-2 text-right tabular-nums">{s.st === 'BOND' ? s.v.toFixed(1) + '°C' : s.st === 'TEST' ? `${reasonKo(s.v)} ${s.v}mV` : ''}</td>
                      <td className={cx('border-b border-fab-rule text-right', s.ok ? 'text-fab-ink' : 'text-fab-red')}>{s.ok ? '정상' : '이상'}</td>
                    </tr>
                  ))}
                </tbody></table>
                {badBond ? (
                  <Cause>T+{badBond.t}s 본딩 온도 {badBond.v.toFixed(1)}°C가 관리 한계({LCL}~{UCL}°C)를 벗어남 → 시스템이 자동 HOLD, 테스트 투입 차단</Cause>
                ) : sel.state === 'FAIL' ? (
                  <Cause>본딩은 정상. 파이널 테스트 {reasonKo(lastStep(sel, 'TEST')!.v)} → 패키지 내부 불량 의심{sel.type === '2.5D' ? '. 칩렛 하나만 불량이어도 패키지 전체 폐기' : ''}</Cause>
                ) : null}
              </div>
            )}
          </Box>
        </div>
      </div>
    </>
  )
}

function Cause({ children }: { children: ReactNode }) {
  return (
    <div className="mt-3 border-l-2 border-fab-red py-1 pl-3 text-[14px]">
      <span className="mr-2 font-mono text-[11px] tracking-[.14em] text-fab-red">TRACE</span>{children}
    </div>
  )
}
