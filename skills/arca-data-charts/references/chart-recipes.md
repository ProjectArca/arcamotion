# Chart & Data Visualization Recipes (SVG + Canvas 2D)

Every chart in ArcaMotion must be **mathematically exact** — never eyeball bar heights or polyline coordinates. Compute pixel coordinates directly from real data arrays inside `window.film.seek(t)`.

## 1. Coordinate Mapping Helpers (Always Start Here)

```js
function makeScale(domainMin, domainMax, rangeMin, rangeMax) {
  const span = (domainMax - domainMin) || 1;
  return v => rangeMin + ((v - domainMin) / span) * (rangeMax - rangeMin);
}
// Example for chart box x:[180..1740], y:[880..200] (inverted Y for SVG/Canvas)
const sx = makeScale(0, data.length - 1, 180, 1740);
const sy = makeScale(0, maxVal * 1.12, 880, 200);
```

---

## 2. Animated Bar Chart & Bar Chart Race
- **Standard Bar Reveal**: Stagger bars `0.05 s` apart; animate `height` (from bottom baseline `y0`) with `easeOutCubic` over `0.55 s`.
- **Direct Data Labels**: Place exact `tabular-nums` values directly above each bar (`y - 14px`) rather than forcing viewers to squint at Y-axis ticks.
- **Bar Chart Race**:
  1. Interpolate each entity's value linearly between keyframes (`lerp(v0, v1, frac)`).
  2. Sort entities by interpolated value, then smoothly ease each bar's `y` rank slot using a spring/EMA so overtaking rows cross smoothly instead of teleporting.

---

## 3. Progressive Line & Area Chart (SVG `stroke-dashoffset`)
- Build an exact SVG `<path d="M x0 y0 L x1 y1 ...">` from `sx(i)` and `sy(val)`.
- Compute exact cumulative path length in JS (`len += Math.hypot(x - px, y - py)`) so you don't even need `getTotalLength()`.
- Set `stroke-dasharray="${len}"` and `stroke-dashoffset="${(len * (1 - p)).toFixed(1)}"`.
- **Leading Beacon Dot**: Position a glowing `<circle>` at the exact interpolated `(x(p), y(p))` tip of the line, with a live floating callout pill showing the exact value at `p`.
- **Gradient Area Fill**: Clip the filled polygon under the curve with `<clipPath>` rectangle `width = x(p) - x0`.

---

## 4. Financial Candlestick & Volume Chart (Canvas 2D)
- Draw each candle `{ o, h, l, c, vol }` cleanly on crisp pixel centers (`Math.round(x) + 0.5`):
  - **Bullish (`c >= o`)**: `#10b981` body & wick.
  - **Bearish (`c < o`)**: `#ef4444` body & wick.
  - **Wick**: `1.5px` line from `sy(h)` to `sy(l)`.
  - **Body**: Filled rect from `sy(Math.max(o, c))` to `sy(Math.min(o, c))` (min height `2px` for doji).
- **Animate**: Reveal candles progressively left-to-right (`count = p * candles.length`), with the active rightmost candle smoothly growing from `o` to `c` during its beat. Add a crisp moving-average polyline (`SMA-20`) + live top-right price ticker badge.

---

## 5. Donut / Radial Gauge & Ruler Progress Meter
- **SVG Donut**: Circle radius `r`, circumference `C = 2 * Math.PI * r`. For slice fraction `f`, set `stroke-dasharray="${(C * f * p).toFixed(2)} ${C.toFixed(2)}"` and cumulative `stroke-dashoffset`. Rotate `<svg>` `-90deg` so 0% starts at 12 o'clock.
- **Precision Ruler Progress Meter**: Draw minor (`10px`) and major (`26px`) vertical tick marks along a sliding horizontal track; lock a stationary red/cyan indicator needle at center (`x = 960`) and translate the ruler track leftward as progress advances (`0% -> 100%`).

---

## 6. Side-by-Side Comparison / Benchmark Strip
- Put winner bar at top in saturated brand accent; competitors below in muted slate (`#334155`).
- Animate all bars simultaneously over `0.85 s` (`easeOutExpo`) so the viewer feels the speed/size multiplier proportionally.
- Pop the multiplier badge (`"4.9× faster"`) `0.15 s` after the winner bar lands, accompanied by `sfx:pop`.
