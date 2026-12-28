# 8 Caption & Subtitle Recipes (ArcaMotion-Native)

Drop-in CSS + deterministic `window.film.seek(t)` engines for every Grill Composer `captions` option. All CSS uses 100% ArcaMotion-supported properties (zero warnings in `arcamotion check`).

---

## 1. `kinetic-type` (Word Slam — Default for Short Reels)
```css
.word-slam {
  position: absolute; left: 72px; right: 160px; top: 1260px;
  text-align: center; font-size: 92px; font-weight: 900;
  line-height: 1.02; letter-spacing: -0.035em; text-transform: uppercase;
  color: #ffffff;
  text-shadow: 0 8px 0 #111111, 0 14px 28px rgba(0, 0, 0, 0.55);
}
.word-slam .pop { color: #ffd60a; }
```
```js
function renderWordSlam(el, t, cues) {
  const c = cues.find(x => t >= x.t0 && t < x.t1);
  if (!c) { el.style.opacity = '0'; return; }
  const dt = t - c.t0;
  const p = Math.min(1, dt / 0.16);
  // Punchy slam from 1.28 -> 1.00
  const sc = 1 + 0.28 * Math.pow(1 - p, 3);
  el.style.opacity = '1';
  el.style.transform = `scale(${sc.toFixed(4)})`;
  el.innerHTML = c.words.map((w, i) => i === c.hi ? `<span class="pop">${w}</span>` : w).join(' ');
}
```

## 2. `karaoke-pill` (Active-Word Highlight)
- Render all 3–5 words of the current cue inside a flex row (`gap: 14px; justify-content: center; flex-wrap: wrap`).
- Compute `activeIdx = Math.floor(((t - c.t0) / (c.t1 - c.t0)) * c.words.length)`.
- Style active word with `background: #38bdf8; color: #090b10; padding: 6px 16px; border-radius: 12px; transform: scale(1.08);` and inactive words with `color: #f8fafc`.

## 3. `hormozi-bold` (Creator Viral Pop)
- Extra-heavy uppercase (`86px`, weight `900`), hard multi-direction ink outline via layered `text-shadow`:
  `text-shadow: -4px -4px 0 #000, 4px -4px 0 #000, -4px 4px 0 #000, 4px 4px 0 #000, 0 10px 0 #000;`
- Color-code key words: **Money/Growth/Win** -> `#4ade80` (neon green), **Warning/Mistake** -> `#f87171` (red), **Focus/Hook** -> `#facc15` (yellow).
- Add tiny alternating tilt (`rotate(-2deg)` on even cues, `rotate(+2deg)` on odd cues) on entry pop.

## 4. `comic-bubble` (Graphic-Novel Speech / Caption Box)
```css
.comic-cap {
  position: absolute; left: 72px; right: 160px; top: 1280px;
  padding: 22px 30px; border-radius: 10px;
  background: #ffd60a; color: #111111;
  border: 6px solid #111111; box-shadow: 10px 10px 0 #111111;
  font-size: 46px; font-weight: 900; line-height: 1.12; text-transform: uppercase;
}
```

## 5. `vox-highlighted` (Editorial Marker Sweep)
- Render sentence cleanly in `#18181b` inside a warm cream strip (`#f4efe6`).
- Wrap the key phrase in `<span class="hl-wrap">` with an underlying yellow bar (`#fde047`) animating `scaleX(0 -> 1)` over the first `0.35 s` of the cue.

## 6. `minimal-subtitle` (Broadcast / Cinema Clean)
- Anchor at `bottom: 84px`, centered translucent dark plate (`background: rgba(9, 13, 22, 0.78); padding: 14px 28px; border-radius: 12px; font-size: 38px; font-weight: 600; color: #f8fafc`). Zero bounce — crisp `0.15 s` opacity crossfade.

## 7. `typewriter-mono` (CLI / Developer Style)
- Monospace `34px`, dark terminal strip (`#0b111e`, `border: 1.5px solid #38bdf8`), reveal `Math.floor(prog * text.length)` chars plus blinking `_` caret.

## 8. `vtt-track` (Native Zero-JS `<track>`)
Place directly inside the composition container:
```html
<div id="stage" data-composition-id="main" data-width="1920" data-height="1080" data-fps="30" data-duration="30">
  <track src="captions.vtt">
</div>
```
ArcaMotion parses standard WebVTT (`.vtt`) and SubRip (`.srt`) cue timestamps natively and renders clean timed captions automatically.
