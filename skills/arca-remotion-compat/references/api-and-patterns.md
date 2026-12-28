# `window.Remotion` API & Component Migration Patterns

ArcaMotion ships a built-in zero-dependency `window.Remotion` runtime shim so frame-driven Remotion compositions render natively at 60 fps with zero Chromium, Node, or Webpack overhead.

## 1. Built-In `window.Remotion` API Surface

| API | Signature & Behavior |
|-----|----------------------|
| `useCurrentFrame()` | Returns exact deterministic integer frame `Math.floor(t * fps)` |
| `useVideoConfig()` | Returns `{ width, height, fps, durationInFrames }` from `data-*` attributes |
| `interpolate(input, inputRange, outputRange, opts)` | Piecewise linear interpolation with `extrapolateLeft` / `extrapolateRight` (`'extend' \| 'clamp' \| 'identity'`) and optional `easing` fn |
| `spring({ frame, fps, config, delay, durationInFrames })` | Analytic/RK4 spring physics (`damping: 10`, `stiffness: 100`, `mass: 1`, `overshootClamping: false`) |
| `Easing` | Standard curves: `linear`, `quad`, `cubic`, `out(fn)`, `inOut(fn)` |
| `random(seed)` | Deterministic PRNG identical across all parallel chunk workers (never use `Math.random()`) |
| `registerComposition(cfg)` | Registers `{ fps, durationInFrames, render(frame, t) }` directly with ArcaMotion's seek loop |

---

## 2. Porting a Remotion Scene to Pure ArcaMotion HTML

**Before (React/Remotion JSX)**:
```tsx
const frame = useCurrentFrame();
const { fps } = useVideoConfig();
const scale = spring({ frame: frame - 15, fps, config: { damping: 12, stiffness: 180 } });
const opacity = interpolate(frame, [0, 20], [0, 1], { extrapolateRight: 'clamp' });
```

**After (Zero-Build ArcaMotion HTML)**:
```html
<div id="stage" data-composition-id="main" data-width="1920" data-height="1080" data-fps="60" data-duration="5">
  <div id="card">Hello ArcaMotion</div>
</div>
<script>
const { registerComposition, useVideoConfig, interpolate, spring } = window.Remotion;
const card = document.getElementById('card');

registerComposition({
  fps: 60,
  durationInFrames: 300,
  render(frame) {
    const { fps } = useVideoConfig();
    const scale = spring({ frame: frame - 15, fps, config: { damping: 12, stiffness: 180 } });
    const opacity = interpolate(frame, [0, 20], [0, 1], { extrapolateLeft: 'clamp', extrapolateRight: 'clamp' });
    card.style.opacity = String(opacity);
    card.style.transform = `scale(${scale.toFixed(4)})`;
  }
});
</script>
```

---

## 3. Sequence & Series Choreography Helper

When porting multi-`<Sequence>` timelines, define a tiny local helper so every scene receives its own 0-based `localFrame`:
```js
function mountSequence(el, globalFrame, from, durationInFrames, renderFn) {
  const local = globalFrame - from;
  if (local < 0 || local >= durationInFrames) {
    el.style.display = 'none';
    return;
  }
  el.style.display = 'flex';
  renderFn(local, durationInFrames);
}
```

## 4. Common Migration Gotchas

1. **Replace `staticFile('img.png')`** with relative path `'./img.png'` (relative to `index.html`).
2. **Replace `<Audio src={...} startFrom={...} />`** with native `<audio src="..." data-start="..." data-volume="...">`.
3. **Replace `<Video src={...} />`** with native `<video src="..." data-start="..." data-trim-start="...">`.
4. **Verify with `arcamotion check index.html`** — any missing global or JS exception fails loudly with exit code `1`.
