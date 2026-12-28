# Logo Reveal Patterns (ArcaMotion Recipes)

Six battle-tested SVG + CSS logo reveal patterns that run deterministically in ArcaMotion at 60 fps and export cleanly with `--alpha`.

## 1. Blueprint Stroke-Draw -> Solid Fill
1. Duplicate the logo SVG paths: bottom layer = filled shape (`opacity: 0`), top layer = `fill="none" stroke="#38bdf8" stroke-width="3"`.
2. Phase 1 (`0.0 – 1.4 s`): Animate `stroke-dashoffset` from `pathLen` to `0` (`easeInOutCubic`).
3. Phase 2 (`1.3 – 1.9 s`): Fade fill layer `opacity: 0 -> 1` while fading wireframe stroke `1 -> 0`.
4. Phase 3 (`1.8 – 2.5 s`): Slide wordmark out from behind a vertical clip mask next to the mark.

## 2. Geometric Assembly (Modular Stagger)
- Decompose mark into 3–6 primitives (triangles, rings, bars).
- At `t = 0`, offset each piece radially outward by `40–80px` with `rotate(±30deg)` and `opacity: 0`.
- Converge every piece to `(0, 0, 0deg)` staggered by `0.07 s` with critically damped spring easing.
- Fire a crisp `sfx:click` or `sfx:pop` on the final locking piece.

## 3. Liquid Metaball Merge (SVG Filter)
- Place 2–4 brand-colored circles inside a `<g filter="url(#goo)">` (`feGaussianBlur stdDeviation="12"` + alpha threshold `feColorMatrix values="1 0 0 0 0  0 1 0 0 0  0 0 1 0 0  0 0 0 22 -9"`).
- Orbit circles inward until they fuse into a single glowing orb at `t = 1.2 s`, then cross-dissolve (`0.25 s`) into the razor-sharp vector logo mark.

## 4. Diagonal Specular Glint Finish (Phase 3 Polish)
Add a subtle light sweep across the finished logo mark during the hold phase (`t = 2.6 – 3.3 s`):
```html
<defs>
  <linearGradient id="glint" x1="0" y1="0" x2="1" y2="0.3">
    <stop offset="0%" stop-color="#fff" stop-opacity="0"/>
    <stop offset="50%" stop-color="#fff" stop-opacity="0.55"/>
    <stop offset="100%" stop-color="#fff" stop-opacity="0"/>
  </linearGradient>
  <clipPath id="logo-clip"><!-- exact logo path --></clipPath>
</defs>
<rect id="glint-bar" x="-300" y="0" width="220" height="400" fill="url(#glint)" clip-path="url(#logo-clip)"/>
```
Sweep `glint-bar`'s `x` from `-300` to `+600` over `0.65 s` (`easeInOutSine`).

## 5. Curtain / Axis Split Lockup
- Draw a crisp `2px` vertical hairline in the center (`scaleY(0 -> 1)` in `0.35 s`).
- Slide the **mark** out to the left of the hairline (`overflow: hidden` mask) and the **wordmark** out to the right (`0.4 – 1.2 s`).
- Retract the hairline (`scaleY(1 -> 0)`) once both halves settle.

## 6. Transparent Alpha Delivery Checklist
When rendering `--alpha` stings:
- Set `html, body, #stage { background: transparent !important; }` (no opaque backdrop div!).
- Avoid `mix-blend-mode: screen` on transparent alpha — use normal alpha gradients (`rgba(...)`) so glow halos composite cleanly over both dark and light footage in Premiere/Resolve/Final Cut.
- Export: `arcamotion render logo.html --alpha --format mov --codec prores -f 60 -o logo_alpha.mov` (ProRes 4444) or `--alpha --format webm --codec vp9 -o logo_alpha.webm`.
