---
name: arca-data-charts
description: Build accurate, publication-grade animated charts, financial candlesticks, sequenced infographics, and ruler/progress meters in ArcaMotion with exact data fidelity, parametric --variables, and --batch rendering. Consolidated from chart-animation, animated-infographic, remotion-candlestick, and ruler-progress-render.
---

# ArcaMotion — Animated Charts & Data Infographics

Animate real numbers with editorial clarity and zero chart distortion. Render directly in **ArcaMotion** using crisp SVG vector geometry, Canvas 2D high-density plots, and parametric `--variables` / `--batch` templates.

## Core Data Integrity Rules
1. **Exact numbers only**: never round away precision arbitrarily or fabricate data points. Bar lengths, slice angles, and Y-axis heights must be computed directly from the dataset.
2. **Baseline honesty**: bar charts start at `0`; if a zoomed financial axis is used (e.g., candlestick charts), label the Y-axis ticks explicitly.
3. **Readable at 1080p**: axis labels ≥ `22px`, callout numbers ≥ `48px` (`font-variant-numeric: tabular-nums` / monospace), high contrast against the surface.

## Chart & Infographic Patterns

### 1. Bar Chart & Racing Bars
- Compute rank order smoothly per frame `t` by interpolating values across time buckets (`lerp`), then mapping sorted rank → `top` Y position with smooth damping.
- Animate bar width via `scaleX` or `width` (`transform-origin: 0 50%`) and sync the numeric label right beside the bar tip.

### 2. Line / Area Reveal & Callout Markers
- Build the SVG `<path d="M...">` from data points and reveal left-to-right via `clip-path: inset(0% R% 0% 0%)` or `stroke-dasharray` (`pathLength="1"`).
- Pop milestone dots + value badges at exact X-pass timestamps paired with `<audio src="sfx:pop">`.

### 3. Financial Candlestick Terminal
- Draw OHLC candles on a full-resolution `<canvas width="1920" height="1080">` (`ctx.getContext('2d')`): thin wick (`lineWidth: 2`) + green/red body (`fillRect`), moving-average polyline overlay, volume histogram along bottom 18%, and crisp monospace price/date crosshair HUD.

### 4. Sequenced Infographic & Ruler Progress Meter
- Break complex infographics into 3–5 sequential reveals (headline → hero metric → comparative breakdown → takeaway) so viewers never face a wall of simultaneous numbers.
- **Ruler Progress Bar**: horizontal tick scale (major ticks every 10%, minor ticks every 2%) sliding beneath a fixed accent needle + live tabular readout.

## Parametric & Batch Data Rendering
Inject dataset payloads via `--variables` or render 100 personalized charts via `--batch`:

```html
<script>
  const cfg = window.__variables || { title: "Q4 Revenue", values: [12, 24, 39, 58] };
</script>
```
```sh
arcamotion render chart.html --variables '{"title":"2026 Growth","values":[18,34,52,89]}' -o growth.mp4
arcamotion render chart.html --batch reports.jsonl -q high
```

## Deep References

- [references/chart-recipes.md](references/chart-recipes.md) — Exact coordinate scales and recipes for animated bar/race charts, SVG line/area draws, OHLC candlesticks, radial gauges, ruler progress meters, and benchmark strips.
- [references/data-pipeline.md](references/data-pipeline.md) — Parametric `window.__variables`, `--batch jobs.jsonl` mass rendering, and data-integrity verification checklist.
