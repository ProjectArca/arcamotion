---
name: arca-remotion-compat
description: Author and render Remotion-style frame-driven programmatic videos natively in ArcaMotion using the built-in window.Remotion compatibility shim (useCurrentFrame, useVideoConfig, spring, interpolate, Easing) without Node/Chromium overhead. Rebranded from remotion-video.
---

# ArcaMotion — Remotion-Style Programmatic Video

Write deterministic, frame-indexed programmatic videos using familiar **Remotion** primitives (`useCurrentFrame`, `useVideoConfig`, `spring`, `interpolate`, `Easing`, `random`, `staticFile`) — rendered natively at 100+ fps by **ArcaMotion** with zero Chromium or `node_modules`.

## Built-In `window.Remotion` API

Available automatically in every ArcaMotion HTML composition:

```html
<!doctype html>
<html>
<head><style>
  * { margin:0; padding:0; box-sizing:border-box; }
  html, body { width:1920px; height:1080px; background:#0b0b12; color:#f4f1ea; font-family:sans-serif; }
  #hero { position:absolute; left:160px; top:380px; font:900 120px/1.05 sans-serif; }
</style></head>
<body>
  <div data-composition-id="main" data-width="1920" data-height="1080" data-fps="60" data-duration="5">
    <div id="hero">Frame-Exact Motion</div>
  </div>
  <script>
    const { registerComposition, spring, interpolate, Easing } = window.Remotion;
    const hero = document.getElementById('hero');

    registerComposition({
      fps: 60,
      durationInFrames: 300,
      render(frame) {
        const pop = spring({ frame, fps: 60, config: { damping: 14, stiffness: 140, mass: 1 } });
        const fadeOut = interpolate(frame, [240, 290], [1, 0], {
          extrapolateLeft: 'clamp', extrapolateRight: 'clamp', easing: Easing.out(Easing.cubic)
        });
        hero.style.opacity = String(Math.min(1, pop) * fadeOut);
        hero.style.transform = `translateY(${(1 - pop) * 90}px) scale(${0.92 + 0.08 * pop})`;
      }
    });
  </script>
</body>
</html>
```

## Sequence Timing Pattern
Simulate `<Sequence from={F} durationInFrames={D}>` cleanly inside `render(frame)`:
```js
function seq(el, frame, from, dur, fn) {
  const local = frame - from;
  const on = local >= 0 && local < dur;
  el.style.visibility = on ? 'visible' : 'hidden';
  if (on && fn) fn(local, local / dur);
}
```

## Migration Checklist (From Chromium Remotion → ArcaMotion)
1. Replace CSS transitions / `useEffect` timers with pure `render(frame)` calculations.
2. Replace `Math.random()` with `window.Remotion.random(seed)`.
3. Put `<audio>`, `<video>`, and `<track>` directly in the composition DOM so ArcaMotion handles frame-accurate muxing natively.
4. Validate with `arcamotion check index.html` and render with `arcamotion render index.html -f 60 -o out.mp4`.

## Deep References

- [references/api-and-patterns.md](references/api-and-patterns.md) — Complete `window.Remotion` shim API table, side-by-side React/Remotion to pure ArcaMotion migration examples, `<Sequence>` choreography helpers, and gotchas.
