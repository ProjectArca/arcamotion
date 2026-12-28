---
name: arca-animation-principles
description: Master motion craft, Disney's 12 animation principles, art direction, easing physics, timing/spacing, and anti-AI-slop rules for ArcaMotion compositions. Consolidated from Disney animation rules, animation principles, and motion art direction.
---

# ArcaMotion — Animation Principles & Art Direction

Design motion for readable intent, physical weight, rhythm, and distinct visual personality. Never settle for linear tweens, generic purple-neon AI gradients, or slide-deck fades.

## 1. Workflow Before Writing Code

1. **One-sentence action brief**: define subject, intention, driving force, destination, and emotional feel.
2. **Visual lock (1 palette, 1 style)**: commit to 1 surface color, 1 ink color, 1 primary accent, and at most 1 secondary accent. Ban default blue-purple gradients and glowing neon blobs unless explicitly requested by the brand.
3. **Motion hierarchy**: primary action leads; secondary actions lag by 2–4 frames (`33–66 ms`); accents (particles, trails, flashes) support impact and never hide weak posing.
4. **Block semantic phases** before tuning curves:
   - `Rest` → `Anticipation (15–20%)` → `Launch / Action (50%)` → `Apex / Impact` → `Overshoot` → `Follow-through & Settle (30%)`.

## 2. The 12 Principles Applied to Procedural Code

| Principle | Practical ArcaMotion Rule |
| --- | --- |
| **Squash & Stretch** | Conserve area (`sx * sy ≈ 1.0`). Compress on contact, stretch along velocity vector on launch. |
| **Anticipation** | Pull back 6–12% opposite to travel direction for 2–5 frames before any big move. |
| **Staging** | One focal event per beat. Keep 30%+ negative space; ensure the hero reads clearly in silhouette. |
| **Follow-Through & Overlap** | Child elements, tails, badges, and text lines trail parent motion by `0.04–0.12s` with looser damping. |
| **Slow In / Slow Out** | Judge *spacing*, not curve names. Use exponential out (`1 - 2^(-10p)`) for snappy UI snaps; cubic in-out for camera travel. |
| **Arcs** | Move elements along subtle curved arcs (`y - sin(PI * p) * lift`), never robotic straight diagonals. |
| **Secondary Action** | Micro-reactions (shadow expanding, icon tilt, border pulse) triggered at primary contact. |
| **Timing & Rhythm** | Lock cuts and impacts to a BPM grid (e.g., `B = 60 / 128`). Alternate fast accents with deliberate reading holds. |
| **Exaggeration** | Overshoot slightly (`back.out(1.7..2.4)`), then settle cleanly so elements feel alive, not stiff. |
| **Solid Drawing / Depth** | Use consistent 3D perspective (`perspective: 1600px`), grounded shadows, and consistent light direction. |
| **Appeal** | Bold typography hierarchy (display 900 + crisp mono HUD), tactile materials, authentic product assets. |
| **Deterministic Pure Math** | Every property is `f(t)` with seeded PRNG — never `Math.random()` or stateful frame accumulation. |

## 3. Drop-In Deterministic Motion Helpers

Paste into any ArcaMotion `<script>` block:

```js
const clamp = (x, a = 0, b = 1) => Math.max(a, Math.min(b, x));
const lerp = (a, b, p) => a + (b - a) * p;
const seg = (t, start, dur) => clamp((t - start) / dur);
const EZ = {
  in: p => p * p * p,
  out: p => 1 - (1 - p) ** 3,
  io: p => p < 0.5 ? 4 * p ** 3 : 1 - (2 - 2 * p) ** 3 / 2,
  expo: p => p >= 1 ? 1 : 1 - 2 ** (-10 * p),
  back: (p, k = 1.7) => 1 + (k + 1) * (p - 1) ** 3 + k * (p - 1) ** 2,
  spring: (t, w = 14, z = 0.78) => {
    if (t <= 0) return 0;
    if (z >= 1) return 1 - Math.exp(-w * t) * (1 + w * t);
    const wd = w * Math.sqrt(1 - z * z);
    return 1 - Math.exp(-z * w * t) * (Math.cos(wd * t) + (z * w / wd) * Math.sin(wd * t));
  }
};
const rng = seed => () => {
  seed = (seed + 0x6D2B79F5) | 0;
  let t = Math.imul(seed ^ (seed >>> 15), 1 | seed);
  t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
  return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
};
```

## 4. Visual QA Checklist
- Sample 5+ stills with `arcamotion snapshot index.html --at ...` covering anticipation, peak motion, and final settle.
- Verify every action reads clearly from still frames alone without needing motion blur to explain it.
- Ensure contact anchors never drift during squash/stretch or settle.

## Deep References

- [references/twelve-principles.md](references/twelve-principles.md) — Disney's 12 animation principles translated directly into procedural CSS/JS/Canvas equations.
- [references/easing-curves.md](references/easing-curves.md) — Analytic easing functions, critically/under-damped spring physics, and motion spacing charts.
- [references/direction-playbook.md](references/direction-playbook.md) — Art direction briefs, visual locking, negative space discipline, and pre-render QA checklists.
