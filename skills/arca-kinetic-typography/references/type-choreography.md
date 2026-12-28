# Kinetic Typography Choreography Patterns

Ten deterministic, copy-paste-ready typography animations engineered for ArcaMotion (`window.film.seek(t)`).

## 1. Masked Baseline Rise (Editorial Gold Standard)
- Wrap each line in `overflow: hidden; display: inline-block`.
- Animate child `translateY(115% -> 0%)` with `easeOutQuart` (`1 - (1-p)^4`) over `0.45 s`.
- Exit cleanly by sliding upward (`translateY(0% -> -115%)`) over `0.28 s` with `easeInCubic`.

## 2. Tracking Expansion / Compression (Cinematic Title)
- Start `letter-spacing: 0.45em; opacity: 0; transform: scale(1.06)`.
- Settle to `letter-spacing: 0.08em; opacity: 1; transform: scale(1.0)` over `1.4 s` with `easeOutExpo`.
- Pair with `sfx:shimmer` or `sfx:pad`.

## 3. Highlighter Marker Sweep (Vox Editorial)
- Put a `position: relative; display: inline-block` span around the emphasized phrase.
- Place an absolutely positioned `<span class="hl">` behind text (`z-index: -1; background: #fde047; transform-origin: left center`).
- Animate `scaleX(0 -> 1)` over `0.32 s` right after the sentence lands (`t = t_settle + 0.25s`).

## 4. Slot-Machine Odometer / Metric Roll
- Stack digits `0..9` vertically inside a fixed-height `overflow: hidden` column (`height: 1em; line-height: 1em`).
- Drive `translateY(-digitPos * 100%)` smoothly from `0` to target digit with staggered `0.08 s` delay right-to-left (ones digit spins fastest, thousands settles cleanly).

## 5. Chromatic RGB Slam (Hype / Tech Reveal)
```js
function slamStyle(t, tHit) {
  const dt = t - tHit;
  if (dt < 0) return { opacity: 0, transform: 'scale(1.6)', shadow: 'none' };
  const decay = Math.exp(-dt * 12);
  const sc = 1 + decay * 0.25;
  const split = (decay * 10).toFixed(1);
  return {
    opacity: 1,
    transform: `scale(${sc.toFixed(4)})`,
    shadow: decay > 0.03 ? `-${split}px 0 0 #00e5ff, ${split}px 0 0 #ff2a85` : 'none'
  };
}
```
Pair exact `tHit` with `<audio src="sfx:impact" data-start="...">`.

## 6. Beat-Synced Color Inversion
- On a musical downbeat (`t >= tBeat`), flip stage `#stage` from `#09090b` bg / `#fafafa` fg to `#fafafa` bg / `#09090b` fg for 1–2 beats, then restore. Instant graphic impact with zero heavy filters.

## 7. Split-Curtain Reveal (Center Out)
- Clip a full-width word with `clip-path: inset(0 ${50*(1-p)}% 0 ${50*(1-p)}%)` while two hairline vertical cursors travel outward from `x = 50%` to `0%` and `100%`.

## 8. Mechanical CLI Typewriter + Caret
```js
const full = "arcamotion render launch.html -o film.mp4";
const chars = Math.floor(clamp((t - 0.5) / 1.4) * full.length);
const blink = (Math.floor(t * 2.5) % 2 === 0) ? "█" : " ";
termEl.textContent = "$ " + full.slice(0, chars) + (chars < full.length ? "█" : blink);
```

## 9. Ink Press Swiss Monograph Layout
- Divide `1920×1080` with `1px solid #18181b` structural rules into a 3-column × 2-row asymmetric Swiss grid.
- Top-left: index (`01 / 06`) + uppercase category; center-span: massive serif headline (`104px`); bottom-right: monospace caption & timestamp.
- Reveal borders first (`scaleX`/`scaleY` `0 -> 1` in `0.35 s`), then slide typography inside each masked cell.

## 10. Karaoke / Word-Highlighted Subtitles
- Pair `.srt` / `.vtt` `<track>` captions OR drive a custom bottom-third word pill where the active word switches to `background: #facc15; color: #09090b; transform: scale(1.06)` on its exact spoken timestamp.
