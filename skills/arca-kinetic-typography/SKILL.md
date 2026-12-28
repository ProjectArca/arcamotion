---
name: arca-kinetic-typography
description: Kinetic typography, lyric/manifesto reels, masked line reveals, per-word/per-character choreography, dynamic weight/tracking animation, and rhythm-locked editorial text motion in ArcaMotion.
---

# ArcaMotion Kinetic Typography

Use this skill when typography **is** the primary visual subject: manifesto trailers, quote cards, lyric/podcast reels, Ink Press editorial headlines, countdown slams, or high-impact typographic transitions.

## Core Design Principles

1. **Hierarchy Through Scale Contrast**: Pair a massive display line (`110–180px`, weight `800–900`, tracking `-0.04em`) with a restrained micro-kicker (`20–24px`, uppercase, tracking `+0.22em`). Never put two lines at similar sizes (`48px` vs `40px`).
2. **Baseline-Locked Mask Reveals**: Wrap each line in `<span class="line-mask"><span class="line-inner">...</span></span>` with `overflow: hidden; display: inline-block;` and slide `.line-inner` from `translateY(115%)` to `translateY(0%)`. Crisp masked rises always beat generic fade-ins.
3. **Optical Rhythm & Pacing**:
   - **Word stagger**: `0.06–0.10 s` between words (fast enough to read as one phrase).
   - **Line stagger**: `0.12–0.18 s` between lines.
   - **Reading hold**: `0.35 s` base + `0.22 s` per word on screen so viewers effortlessly read the sentence before exit.
4. **No Accidental Wrapping**: Add `white-space: nowrap` on single-line badges, pills, and kinetic word slots. Always verify with `arcamotion snapshot` at peak frames.
5. **Tabular Numerals for Counters**: Always apply `font-variant-numeric: tabular-nums` on ticking numbers, timers, and percentages so glyphs never jitter horizontally.

## Quick Deterministic Split-Word Pattern

```html
<div id="headline" class="hero"></div>
<script>
const words = ["ONE", "NATIVE", "BINARY."];
const el = document.getElementById("headline");
const spans = words.map((w, i) => {
  const mask = document.createElement("span");
  mask.style.cssText = "display:inline-block;overflow:hidden;vertical-align:bottom;margin-right:24px;";
  const inner = document.createElement("span");
  inner.textContent = w;
  inner.style.cssText = "display:inline-block;";
  if (i === 2) inner.style.color = "#38bdf8";
  mask.appendChild(inner);
  el.appendChild(mask);
  return inner;
});

window.film = {
  duration: 4,
  seek(t) {
    spans.forEach((sp, i) => {
      const p = Math.max(0, Math.min(1, (t - i * 0.11) / 0.42));
      const e = 1 - Math.pow(1 - p, 4);
      sp.style.transform = `translateY(${((1 - e) * 110).toFixed(1)}%)`;
      sp.style.opacity = String(Math.min(1, p * 2.5));
    });
  }
};
window.film.seek(0);
</script>
```

## Deep References

- [references/type-choreography.md](references/type-choreography.md) — 10 signature kinetic typography patterns (masked rise, slot-machine odometer, highlighter sweep, tracking expansion, chromatic slam, typewriter cursor, beat-synced color inversion, split-curtain reveal, Ink Press Swiss monograph, kinetic subtitle captions).
