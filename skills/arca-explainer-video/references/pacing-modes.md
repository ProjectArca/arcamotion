# Explainer Pacing Modes Reference

Detailed timing, shot density, camera choreography, and audio alignment for the three ArcaMotion explainer tiers.

## Mode Comparison Matrix

| Parameter | Clean Product Demo | Engaging Storyteller | High-Energy Hype Reel |
|-----------|-------------------|----------------------|-----------------------|
| **Target duration** | 45 – 90 s | 10 – 30 s | 12 – 20 s |
| **Frame rate** | 30 fps | 60 fps | 60 fps |
| **Scene / cut cadence** | 6 – 12 s per section | 0 hard cuts (continuous 1-take camera) | 0.8 – 2.2 s per beat |
| **Text per beat** | Headline + 1-line subcopy (≤ 12 words) | 1 concise label / badge (≤ 5 words) | 1 – 3 punchy words max |
| **Transition grammar** | Smooth opacity + 18px slide or 0.4s push | Shared-element camera pan/zoom (`translate3d` + `scale`) | Match-cut zoom, 3D tumble, light flash, wipe |
| **Spring / easing** | `cubic-bezier(0.22, 1, 0.36, 1)` (zero bounce) | Critically damped spring (`ζ = 0.85`) | Snappy overshoot (`cubic-bezier(0.34, 1.56, 0.64, 1)`) |
| **Audio bed** | Voiceover (`-16 LUFS`) + subtle ambient pad (`-28 LUFS`) | Mid-tempo beat + crisp micro-foley | 124–138 BPM energetic track + `sfx:impact` / `sfx:whoosh` on hits |

---

## Mode 1: Clean Product Demo (45 – 90 s)

Best for SaaS onboarding, investor walkthroughs, documentation tutorials, and enterprise feature releases.

### Beat Architecture (60 s Example)
1. **0.0 – 5.0 s (Problem Hook)**: Dark or warm neutral canvas. One painful metric or broken workflow shown calmly.
2. **5.0 – 12.0 s (Product Reveal)**: Window chrome slides into center frame (`translateY(40px) -> 0`, `scale(0.96 -> 1)`). Brand badge settles.
3. **12.0 – 26.0 s (Core Workflow 1)**: Authentic UI state transition. Animated cursor (`svg` arrow with subtle drop shadow) clicks a real control, triggers instant response.
4. **26.0 – 40.0 s (Core Workflow 2)**: Camera zooms `1.35×` into a detail panel (`transform-origin` locked to target widget), highlights output badge.
5. **40.0 – 52.0 s (Proof / Speed / Scale)**: Compact 3-stat strip (`tabular-nums`) or side-by-side comparison.
6. **52.0 – 60.0 s (CTA Lockup)**: UI recedes (`opacity: 0.12`, `blur(8px)`), logo + URL + CTA pill center cleanly with 2.5 s hold.

### Deterministic UI Cursor Pattern
```js
function evalCursor(t, waypoints) {
  // waypoints: [{ t: 1.0, x: 420, y: 540, click: false }, ...]
  for (let i = 0; i < waypoints.length - 1; i++) {
    const a = waypoints[i], b = waypoints[i + 1];
    if (t >= a.t && t <= b.t) {
      const p = easeInOutCubic((t - a.t) / (b.t - a.t));
      // Slight natural arc perpendicular to travel vector
      const arc = Math.sin(p * Math.PI) * -18;
      return {
        x: a.x + (b.x - a.x) * p,
        y: a.y + (b.y - a.y) * p + arc,
        clicking: b.click && p > 0.92
      };
    }
  }
  const last = waypoints[waypoints.length - 1];
  return { x: last.x, y: last.y, clicking: false };
}
```

---

## Mode 2: Engaging One-Take Storyteller (10 – 30 s)

Best for social product stories, X/LinkedIn launches, and narrative concept explainers where every beat flows physically out of the previous one.

### Continuous World-Stage Pattern
Put all beats inside a single large `.world` container (`width: 5760px; height: 3240px;`) and animate only the `.camera` transform:
```js
function setCamera(el, cx, cy, zoom, rotDeg = 0) {
  // Centers world coordinate (cx, cy) into 1920x1080 viewport
  const tx = 960 - cx * zoom;
  const ty = 540 - cy * zoom;
  el.style.transform = `translate3d(${tx.toFixed(2)}px, ${ty.toFixed(2)}px, 0) scale(${zoom.toFixed(4)}) rotate(${rotDeg.toFixed(2)}deg)`;
}
```
### Rules for One-Take Continuity
- Never cut to black between concepts — pan laterally, dolly in through a card border, or morph a shared icon/accent pill into the next chart/card.
- Keep one persistent **visual anchor** (e.g., an accent dot, cursor, timeline rail, or glowing badge) travelling across beats.
- Use `sfx:whoosh` (`duration: 0.45s`, `volume: 0.35`) right at peak camera velocity (`dp/dt` max, not at start of pan).

---

## Mode 3: High-Energy Hype Promo (12 – 20 s)

Best for launch trailers, conference openers, and feature highlight reels.

### Beat-Locked Grid (128 BPM = 0.46875 s / beat)
- **Bar 1 (0.00 – 1.875 s)**: Rapid 3-word hook kinetic slam (`1 word` every 2 beats) + `sfx:impact`.
- **Bar 2 (1.875 – 3.75 s)**: Fast 3D UI fan-out (`perspective(1200px) rotateY(...)`) + `sfx:swoosh`.
- **Bar 3–4 (3.75 – 7.50 s)**: 3 rapid feature micro-cards (1.25 s each), alternating dark/light inversion beats for visual contrast.
- **Bar 5–6 (7.50 – 11.25 s)**: Metric eruption (`10x`, `0 ms`, `466 KB`) with subtle chromatic offset shadow (`text-shadow: -3px 0 #00e5ff, 3px 0 #ff2a85`) decaying to 0 over 0.25 s.
- **Bar 7–8 (11.25 – 15.00 s)**: Final hero lockup, `sfx:riser` -> `sfx:subdrop` at `12.18 s`, clean CTA hold to `15.00 s`.

### Contrast & Anti-Fatigue Guardrail
- Never strobe full-screen pure white/black faster than 2 Hz.
- Give the eye at least one **0.8 s breathing hold** before the final CTA so the brand name actually registers.
