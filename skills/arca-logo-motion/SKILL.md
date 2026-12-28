---
name: arca-logo-motion
description: Convert a raster logo (PNG/JPG/WebP) into clean, minimal, motion-ready SVG geometry and choreograph brand logo reveals, intros, stings, and transparent alpha lockups in ArcaMotion. Rebranded from pixel2motion.
---

# ArcaMotion — Pixel → Vector → Logo Motion

Transform any static brand mark or raster logo into crisp, low-complexity SVG geometry and choreograph a bespoke brand reveal rendered natively by **ArcaMotion** (MP4, WebM alpha, or ProRes 4444 alpha).

## Phase 1 — Analyze & Write the Motion Brief
1. Inspect the source mark: identify every semantic actor (`#mark`, `#wordmark`, `#swoosh`, `#dot`, `#container`, negative space).
2. Choose 3 **brand motion personality words** (e.g., *engineered, swift, poised* for geometric marks; *organic, warm, fluid* for calligraphic marks).
3. Define usage target: Splash / Video Intro (`1.5–2.5s`), Bumper Sting (`0.8–1.2s`), or Loop (`2–4s`).

## Phase 2 — Minimal Smooth SVG Construction
**Smooth minimal geometry is animatable geometry.** Never ship jagged 400-node auto-traced bitmaps.

### Complexity Ladder (stop at the lowest level that fits cleanly)
1. **Primitives**: `<circle>`, `<rect rx>`, `<ellipse>`, `<line>`, basic transforms.
2. **Primitive composites**: clipped/masked primitives or clean boolean shapes.
3. **Analytic cubic paths**: minimal smooth `M / C / Z` curves preserving G1 tangent continuity.
4. **Smoothed outline paths**: only add knots at real corners or curvature extrema.

### Motion-Ready SVG Rules
- Give every animated part its own `<g id="...">` or element id — never animate brittle `path:nth-child(3)` selectors.
- Split paths along choreography seams (e.g., separate the accent dot from the stem).
- Set `transform-origin` deliberately on rotating/scaling parts.
- For draw-on strokes, ensure the path starts at the logical draw origin and normalize with `pathLength="1"`.
- **Final Frame Contract**: at `t = end`, every transform/opacity/offset must land **identically** on the verified static brand mark.

## Phase 3 — Golden Ratio Choreography

Allocate timeline energy using the **20 : 50 : 30** rule:
- **20% Anticipation / Setup**: subtle tension, spark, or masked container expansion.
- **50% Primary Reveal**: mark draw-on, geometric assembly, or spring pop (`back.out(1.8)`).
- **30% Follow-Through & Wordmark Settle**: staggered letter reveal (`0.03s` per char), accent dot settle, gentle breathing hold.

Pair with native ArcaMotion SFX:
```html
<audio src="sfx:swoosh" data-start="0.05" data-duration="0.45" data-volume="0.7"></audio>
<audio src="sfx:chime" data-start="0.65" data-duration="1.2" data-volume="0.75" data-fx="reverb=0.35"></audio>
```

## Phase 4 — Visual QA & Alpha Export
```sh
arcamotion check logo-reveal.html
arcamotion snapshot logo-reveal.html --at 0.1,0.4,0.8,1.2,1.8 -o /tmp/logo_qa
arcamotion render logo-reveal.html -f 60 -q high -o logo-reveal.mp4
arcamotion render logo-reveal.html --alpha -f 60 -o logo-reveal-alpha.mov
```

## Deep References

- [references/motion-personality.md](references/motion-personality.md) — The 20:50:30 temporal structure, 6 brand motion personality archetypes, and minimal-node `pixel2motion` vectorization rules.
- [references/reveal-patterns.md](references/reveal-patterns.md) — 6 production SVG/CSS logo reveal recipes (blueprint draw-on, modular assembly, metaball merge, diagonal specular glint, axis curtain lockup, and `--alpha` delivery).
