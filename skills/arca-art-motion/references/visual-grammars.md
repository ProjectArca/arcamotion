# Visual Grammars (8 Editorial & Explainer Languages)

Pick **one** primary visual grammar for a composition and follow its typography, layout, texture, and motion rules consistently from frame 0 to the final frame.

## 1. Vox Editorial Explainer
- **Canvas**: Warm newsprint cream (`#f4efe6`) or deep slate (`#141820`), crisp subtle paper grain overlay.
- **Typography**: Bold condensed sans headlines + serif pull-quotes + monospace citations (`SOURCE: ...` in 16px muted corner).
- **Signature Motifs**: Yellow/amber highlighter brush sweeps (`scaleX(0 -> 1)` with `transform-origin: left`), cut-out newspaper headlines, annotated leader lines with circular anchor dots.
- **Motion**: Crisp, journalistic, 0.35s ease-out cuts and map/chart zooms — never bouncy.

## 2. Kurzgesagt Flat-Vector Science
- **Canvas**: Deep cosmos navy (`#0b1026`) or rich twilight gradients with soft concentric halos.
- **Shapes**: Clean geometric SVG icons (circles, rounded pills, layered shadow crescents, cute bird/planet/atom silhouettes) with zero outer strokes — depth comes purely from tinted value planes.
- **Palette**: Saturated jewel tones (coral `#ff5c77`, solar gold `#ffc857`, teal `#2ec4b6`, violet `#7b2cbf`).
- **Motion**: Playful anticipation + overshoot springs (`easeOutBack`), planetary orbits, pop-in scale bursts.

## 3. 3Blue1Brown Mathematical Intuition
- **Canvas**: Pure blackboard (`#000000` or `#0a0c10`).
- **Graphics**: Glowing crisp SVG strokes (`2.5–4px`), coordinate grids (`#1e293b`), parametric curves animated via `stroke-dashoffset`, clean LaTeX-style italic serif symbols (`x`, `θ`, `Σ`, `∫`).
- **Palette**: Signature 3b1b sky blue (`#58c4dd`), gold (`#ffff00` / `#f4d35e`), coral (`#fc6255`), emerald (`#83c167`).
- **Motion**: Smooth morphs, vector arrows extending from origin, area fills sweeping under curves (`easeInOutSine`).

## 4. Keynote / Apple Product Stage
- **Canvas**: Pure black (`#000000`) or clean studio alabaster (`#f5f5f7`).
- **Typography**: Ultra-clean geometric sans (`-0.04em` tight tracking), massive display weight (`800`), subtle silver gradient fill on dark.
- **Signature Motifs**: Hairline glass bento grid cards (`1px solid rgba(255,255,255,0.12)`), razor-sharp hardware/UI mockups, huge single-metric callouts (`"2.4×"`).
- **Motion**: Silky Expo ease-out (`cubic-bezier(0.16, 1, 0.3, 1)`), zero overshoot, subtle slow dolly.

## 5. Financial Times / Economist Data Journalism
- **Canvas**: Iconic salmon paper (`#fff1e5`) or crisp editorial white (`#fafaf8`) with top 4px burgundy/red rule (`#990f3d`).
- **Typography**: Editorial serif titles + crisp sans axis labels + strict `tabular-nums` right-aligned numbers.
- **Signature Motifs**: Horizontal dotted gridlines, direct series end-labels (never detached legend boxes), hairline callout annotations.
- **Motion**: Left-to-right data reveal synced to timeline scrubber date in the top-right corner.

## 6. Whiteboard / Ink Sketch
- **Canvas**: Warm off-white (`#faf8f5`) with subtle dry-erase/paper texture.
- **Graphics**: Hand-drawn-feel SVG paths (`stroke-linecap: round; stroke-linejoin: round`), sketchy underline strokes, circled emphasis rings.
- **Palette**: Charcoal ink (`#1c1917`), marker blue (`#1d4ed8`), highlighter red (`#dc2626`).
- **Motion**: Progressive `stroke-dashoffset` drawing so every icon and arrow appears sketched live in sequence.

## 7. Ink Press / Swiss Editorial Monograph
- **Canvas**: Warm bone (`#f2eee5`) with 1px structural hairline rules (`#18181b`) dividing viewport into asymmetric Swiss grid cells.
- **Typography**: High-contrast serif + grotesque uppercase kickers (`0.18em` tracking), index numbers (`01 / 04`).
- **Motion**: Mechanical sliding mask wipes (`overflow: hidden`), precision column expansions, typewriter metadata ticks.

## 8. Kinetic Type Manifesto
- **Canvas**: High-contrast monochrome (`#09090b` + `#fafafa`) with one surgical accent color (`#ff3b30` or `#ccff00`).
- **Typography**: Display type fills 60–80% of the viewport; weight, scale, kerning, and baseline shifts are the entire visual stage.
- **Motion**: Rhythm-locked word slams, split-line reveals, full-screen color inversion on peak beats.
