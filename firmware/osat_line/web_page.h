// 대시보드 웹페이지 (ESP32 메모리에 그대로 들어간다). 1초마다 /api/state를 읽어 다시 그린다.
#pragma once

static const char DASHBOARD_HTML[] = R"HTML(<!DOCTYPE html>
<html lang="ko"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Mini Fab 대시보드</title>
<style>
body{margin:0;font-family:system-ui,sans-serif;background:#0f1419;color:#e6e6e6}
header{padding:12px 16px;background:#16202a;border-bottom:1px solid #2a3642}
h1{font-size:18px;margin:0}small{color:#8a99a8}
main{display:grid;gap:12px;padding:12px;grid-template-columns:repeat(auto-fit,minmax(300px,1fr))}
section{background:#16202a;border:1px solid #2a3642;border-radius:8px;padding:12px}
h2{font-size:14px;margin:0 0 8px;color:#9fb3c8}
.wafer{display:grid;grid-template-columns:repeat(8,24px);gap:3px}
.d{width:24px;height:24px;border-radius:4px}
.G{background:#2e9e5b}.B{background:#d64545}.Q{background:#24324a}.N{background:transparent}
table{width:100%;border-collapse:collapse;font-size:13px}
td,th{padding:5px;border-bottom:1px solid #2a3642;text-align:left}
tr.sel{background:#22303f}
.tag{padding:1px 6px;border-radius:4px;font-size:12px;font-weight:600}
.RUN{background:#3a4a5c}.WAIT{background:#333}.HOLD{background:#b8860b;color:#000}
.PASS{background:#2e9e5b}.FAIL{background:#d64545}
.big{font-size:28px;font-weight:700}.out{color:#ff6b6b}.ok{color:#5fd38d}
.cause{margin-top:8px;padding:8px;border-left:3px solid #ff6b6b;background:#2a1d1d}
</style></head><body>
<header><h1>AMKOR Mini Fab · 공정 대시보드</h1><small id="clock"></small></header>
<main>
<section><h2>① 웨이퍼 맵 (프로브 테스트)</h2><div id="wafer" class="wafer"></div><p id="kgd"></p></section>
<section><h2>③ 본딩 온도 관리도 (최근 60초)</h2><div><span id="now" class="big"></span> <span id="spec"></span></div><svg id="spc" viewBox="0 0 300 140" width="100%"></svg></section>
<section style="grid-column:1/-1"><h2>Lot 목록</h2><table><thead><tr><th>Lot</th><th>종류</th><th>상태</th><th>Bin</th><th>본딩 온도</th><th>테스트</th></tr></thead><tbody id="lots"></tbody></table></section>
<section style="grid-column:1/-1"><h2>⑤ 선택한 Lot 이력</h2><div id="detail"><small>조회 리더에 트레이를 대 보세요.</small></div></section>
</main>
<script>
const NAMES={BOND:'본딩',TEST:'파이널 테스트',BLOCK:'테스트 투입 차단 (HOLD)',ROUTE:'공정 순서 오류'};
let S=null;
function testReason(v){const t=S.test;if(v<=t.short)return'SHORT';if(v>=t.open)return'OPEN';if(v>=t.lo&&v<=t.hi)return'PASS';return'값 이탈'}
function drawWafer(w){const el=document.getElementById('wafer');el.innerHTML='';
for(const c of w.map){const d=document.createElement('div');d.className='d '+({G:'G',B:'B','?':'Q','.':'N'}[c]);el.appendChild(d)}
document.getElementById('kgd').textContent=(w.probing?'검사 중… ':'')+'양품 다이(KGD) '+w.good+' / '+w.total+' ('+Math.round(w.good/w.total*100)+'%)'}
function drawSpc(b){const y=v=>130-(v-150)/100*120;const W=300;let h='';
for(const [v,c,l] of [[b.ucl,'#ff6b6b','UCL'],[b.target,'#8a99a8','목표'],[b.lcl,'#ff6b6b','LCL']])
h+=`<line x1="0" x2="${W}" y1="${y(v)}" y2="${y(v)}" stroke="${c}" stroke-dasharray="4 3"/><text x="${W-2}" y="${y(v)-3}" fill="${c}" font-size="9" text-anchor="end">${l} ${v}</text>`;
const n=b.live.length;if(n>1){const pts=b.live.map((v,i)=>`${i*(W/59)},${y(v)}`).join(' ');h+=`<polyline points="${pts}" fill="none" stroke="#6cb6ff" stroke-width="2"/>`;
b.live.forEach((v,i)=>{if(v<b.lcl||v>b.ucl)h+=`<circle cx="${i*(W/59)}" cy="${y(v)}" r="3" fill="#ff6b6b"/>`})}
document.getElementById('spc').innerHTML=h;const ok=b.now>=b.lcl&&b.now<=b.ucl;
const now=document.getElementById('now');now.textContent=b.now.toFixed(1)+'°C';now.className='big '+(ok?'ok':'out');
document.getElementById('spec').textContent='관리 한계 '+b.lcl+' ~ '+b.ucl+'°C '+(ok?'· 정상':'· 이탈!')}
function stepOf(l,name){for(let i=l.steps.length-1;i>=0;i--)if(l.steps[i].st===name)return l.steps[i]}
function drawLots(){const tb=document.getElementById('lots');tb.innerHTML='';
for(const l of S.lots){const b=stepOf(l,'BOND'),t=stepOf(l,'TEST');const tr=document.createElement('tr');if(l.name===S.selected)tr.className='sel';
tr.innerHTML=`<td>${l.name}</td><td>${l.type}</td><td><span class="tag ${l.state}">${l.state}</span></td><td>${l.bin||'-'}</td><td class="${b&&!b.ok?'out':''}">${b?b.v.toFixed(1)+'°C':'-'}</td><td>${t?testReason(t.v)+' ('+Math.round(t.v)+'mV)':'-'}</td>`;tb.appendChild(tr)}}
function drawDetail(){const l=S.lots.find(x=>x.name===S.selected);if(!l)return;
let h=`<p><b>${l.name}</b> · ${l.type==='2.5D'?'2.5D 칩렛 패키지':'일반 패키지'} · UID ${l.uid} · <span class="tag ${l.state}">${l.state}</span></p><table>`;
for(const s of l.steps){let v=s.st==='BOND'?s.v.toFixed(1)+'°C':s.st==='TEST'?testReason(s.v)+' ('+Math.round(s.v)+'mV)':'';
h+=`<tr><td>T+${s.t}s</td><td>${NAMES[s.st]||s.st}</td><td>${v}</td><td class="${s.ok?'ok':'out'}">${s.ok?'정상':'이상'}</td></tr>`}
h+='</table>';const bad=l.steps.find(s=>s.st==='BOND'&&!s.ok);
if(bad)h+=`<div class="cause"><b>원인 추적:</b> T+${bad.t}s 본딩 온도 ${bad.v.toFixed(1)}°C가 관리 한계(${S.bond.lcl}~${S.bond.ucl}°C)를 벗어남 → 시스템이 자동 HOLD</div>`;
else if(l.state==='FAIL'){const t=stepOf(l,'TEST');h+=`<div class="cause"><b>원인 추적:</b> 본딩은 정상. 파이널 테스트 ${testReason(t.v)} → 패키지 내부(다이·칩렛) 불량 의심${l.type==='2.5D'?' · 칩렛 하나만 불량이어도 패키지 전체 폐기':''}</div>`}
document.getElementById('detail').innerHTML=h}
async function tick(){try{S=await (await fetch('/api/state')).json();
document.getElementById('clock').textContent='가동 '+S.t+'초 · Lot '+S.lots.length+'개';
drawWafer(S.wafer);drawSpc(S.bond);drawLots();drawDetail()}catch(e){document.getElementById('clock').textContent='연결 끊김…'}}
tick();setInterval(tick,1000);
</script></body></html>)HTML";
