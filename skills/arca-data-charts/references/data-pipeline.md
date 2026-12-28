# Data Pipeline, Parametric `--variables`, & `--batch` Rendering

Build one chart/infographic template once, then render 1 or 1,000 personalized videos directly from JSON/CSV data with ArcaMotion.

## 1. Injecting Data via `--variables`

ArcaMotion injects `--variables` JSON (or `--variables-file`) directly into `window.__variables` (and `HF_VARIABLES`) before the composition runs:

```sh
arcamotion render chart.html \
  --variables '{"title":"Q4 Revenue","unit":"$M","accent":"#38bdf8","points":[12,19,28,44,61]}' \
  -o q4_revenue.mp4
```

Inside `chart.html`, always provide sane fallback defaults so `arcamotion check` and standalone renders work with zero flags:
```js
const V = Object.assign({
  title: "Monthly Throughput",
  unit: "req/s",
  accent: "#38bdf8",
  points: [120, 185, 240, 390, 520, 680],
  labels: ["Jan", "Feb", "Mar", "Apr", "May", "Jun"]
}, window.__variables || {});
```

## 2. Batch Mass-Rendering (`--batch jobs.jsonl`)

Generate hundreds of customized metric cards, weekly digests, or localized charts in one command using JSON Lines (`jobs.jsonl`):

```jsonl
{"input":"chart.html","output":"out/acme.mp4","variables":{"title":"Acme Corp","points":[10,22,38,59]}}
{"input":"chart.html","output":"out/globex.mp4","variables":{"title":"Globex","points":[14,18,31,47]}}
{"input":"chart.html","output":"out/initech.mp4","variables":{"title":"Initech","points":[8,19,42,76]}}
```
Run:
```sh
arcamotion render --batch jobs.jsonl -f 30 -q standard
```

## 3. Data Integrity Checklist (Zero Hallucinated Numbers)

1. **Always format deterministically**: Use helper `fmtNum(n)` with explicit decimal precision (`toFixed(1)` or `Math.round`) — never print raw floats like `3.1400000000000006`.
2. **Preserve baseline zero on bar charts**: Truncated Y-axes exaggerate small differences and erode viewer trust; always start bar charts at `0` unless explicitly marked with a broken-axis glyph.
3. **Always cite source + units**: Reserve bottom-left (`x: 96, y: 1020`, `18px` muted) for `Source: ... • Units: ...`.
4. **Prevent overlapping labels**: If `points.length > 12`, label every `Math.ceil(points.length / 8)`-th X tick so labels stay cleanly separated.
5. **Verify extremes**: Test `--variables` with both tiny values (`0.01`) and huge values (`9,999,999`) via `arcamotion snapshot --at 3.0` to verify no label overflows the canvas.
