import { StrictMode } from 'react'
import { createRoot } from 'react-dom/client'
import './index.css'
import App from './App.tsx'
import { initTheme } from './theme'

initTheme()

// 웹 글꼴은 실행할 때 붙인다 (하나의 HTML로 묶을 때 외부 주소를 끌어오지 않도록)
const font = document.createElement('link')
font.rel = 'stylesheet'
font.href = 'https://fonts.googleapis.com/css2?family=IBM+Plex+Sans+KR:wght@200;300;400;600&family=DM+Mono:wght@400;500&family=Jura:wght@500&display=swap'
document.head.appendChild(font)

createRoot(document.getElementById('root')!).render(
  <StrictMode>
    <App />
  </StrictMode>,
)
