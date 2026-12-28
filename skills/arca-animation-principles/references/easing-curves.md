# Easing Curves, Spring Physics & Timing Tables

## Standard Analytical Easing Library
```js
const EZ = {
  linear: p => p,
  quadIn: p => p * p,
  quadOut: p => 1 - (1 - p) * (1 - p),
  cubicIn: p => p * p * p,
  cubicOut: p => 1 - Math.pow(1 - p, 3),
  cubicIO: p => p < 0.5 ? 4 * p * p * p : 1 - Math.pow(-2 * p + 2, 3) / 2,
  expoOut: p => p >= 1 ? 1 : 1 - Math.pow(2, -10 * p),
  expoIn: p => p <= 0 ? 0 : Math.pow(2, 10 * p - 10),
  backOut: (p, s = 1.70158) => 1 + (s + 1) * Math.pow(p - 1, 3) + s * Math.pow(p - 1, 2),
  snap: p => 1 + 3.2 * Math.pow(p - 1, 3) + 2.2 * Math.pow(p - 1, 2),
  elasticOut: p => p <= 0 ? 0 : p >= 1 ? 1 : 1 - Math.exp(-5.5 * p) * Math.cos(14 * p),
};
```

## Damped Harmonic Spring Presets (`spring(t, w, z)`)
```js
function spring(t, w = 14, z = 0.82) {
  if (t <= 0) return 0;
  if (z >= 1) return 1 - Math.exp(-w * t) * (1 + w * t);
  const wd = w * Math.sqrt(1 - z * z);
  return 1 - Math.exp(-z * w * t) * (Math.cos(wd * t) + (z * w / wd) * Math.sin(wd * t));
}
```

| Preset Name | `w` (speed) | `z` (damping) | Character | Best Used For |
| --- | --- | --- | --- | --- |
| **Snappy UI** | `22` | `0.86` | Fast, tiny settle | Toggles, buttons, pills, tooltips |
| **Editorial Card** | `14` | `0.80` | Confident, smooth | Panels, windows, dashboard cards |
| **Bouncy Pop** | `18` | `0.58` | Playful overshoot | Badges, icons, chat bubbles, checkmarks |
| **Heavy Hero** | `10` | `0.90` | Massive, authoritative | Full-screen reveals, hero logos |
| **Critically Damped** | `16` | `1.00` | Zero overshoot | Camera pans, metric bars, progress tracks |

## Beat-Grid Timing Reference (128 BPM: `1 beat = 0.46875s`)
- `1/16 beat` (`29 ms`): character-by-character typing or kinetic letter stagger.
- `1/4 beat` (`117 ms`): rapid card grid wave stagger.
- `1/2 beat` (`234 ms`): snap highlight, button click response.
- `1 beat` (`469 ms`): shape morph, wipe transition, scene handoff.
- `2 beats` (`938 ms`): kinetic headline word slam + read.
- `4 beats` (`1.875 s`): single complete micro-scene or product proof beat.
- `8 beats` (`3.75 s`): detailed UI demo or chart reveal with reading hold.
