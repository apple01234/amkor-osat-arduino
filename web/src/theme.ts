// 라이트·다크 모드. 기본은 라이트이고, 고른 값이 있으면 그것을 따른다.
import { useState } from 'react'

export type Theme = 'light' | 'dark'
const KEY = 'minifab-theme'

function saved(): Theme | null {
  try { const v = localStorage.getItem(KEY); return v === 'light' || v === 'dark' ? v : null } catch { return null }
}
const apply = (t: Theme) => { document.documentElement.dataset.theme = t }

/** 첫 화면을 그리기 전에 부른다 (깜빡임 방지) */
export const initTheme = () => apply(saved() ?? 'light')

export function useTheme() {
  const [theme, set] = useState<Theme>(() => (document.documentElement.dataset.theme as Theme) || 'light')
  const toggle = () => {
    const t: Theme = theme === 'dark' ? 'light' : 'dark'
    apply(t); set(t)
    try { localStorage.setItem(KEY, t) } catch { /* 저장이 막힌 환경에서는 이번 방문에만 적용 */ }
  }
  return { theme, toggle }
}
