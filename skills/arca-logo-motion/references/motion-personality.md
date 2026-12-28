# Logo Motion Personality & 20:50:30 Timing Architecture

Every brand logo reveal should feel bespoke to the brand's character — never apply the same bouncy scale-up to a law firm, a developer compiler, and a game studio.

## 1. The 20 : 50 : 30 Temporal Structure

For any logo sting (`2.5 – 5.0 s` total duration):

| Phase | Share | Purpose | Motion Characteristics |
|-------|-------|---------|------------------------|
| **1. Setup / Anticipation** | **20%** (`0.0 – 0.8 s`) | Establish energy & focal point | Dot spark, hairline axis draw, or subtle pull-back anticipation |
| **2. Core Formation** | **50%** (`0.8 – 2.8 s`) | Build the geometric mark + wordmark | Stroke draw, geometric assembly, mask wipe, morph, or 3D fold |
| **3. Resolve & Hold** | **30%** (`2.8 – 4.0 s`) | Brand imprint & stillness | Subtle specular glint across mark + tagline settle + **clean still hold** (min `0.9 s`) |

---

## 2. Six Brand Motion Personalities

Pick the archetype matching the brand before choosing easing curves or SFX:

| Archetype | Brands | Easing & Physics | Signature Motion | SFX Pairing |
|-----------|--------|------------------|------------------|-------------|
| **Precision / Tech** | Compilers, dev tools, AI, infra | `cubic-bezier(0.16, 1, 0.3, 1)` (zero bounce) | Laser `stroke-dashoffset`, grid snap, pixel-to-vector lock | `sfx:click` + `sfx:shimmer` |
| **Luxury / Editorial** | Fashion, architecture, design studios | Ultra-slow `easeOutQuart` (`1.2–1.6 s`) | Tracking compression, razor hairline curtain wipe, soft glint | `sfx:pad` + delicate `sfx:chime` |
| **Playful / Consumer** | Social apps, games, creator tools | Underdamped spring (`ζ = 0.58`) | Squash-and-stretch pop, orbiting color dots fusing into mark | `sfx:pop` + `sfx:chime` |
| **Industrial / Bold** | Hardware, fintech, automotive | Heavy `easeInExpo -> hard stop` | Weighty drop with 2px micro-rebound, solid slab wipe | `sfx:impact` + `sfx:subdrop` |
| **Organic / Liquid** | Creative AI, wellness, audio | Smooth sine + SVG gooey threshold | Metaball merge (`feGaussianBlur` + `feColorMatrix`), ink bloom | `sfx:whoosh` + warm `sfx:pad` |
| **Geometric / Swiss** | SaaS, agencies, data platforms | Critically damped (`ζ = 0.90`) | Modular primitive rotation (`90°` folds) snapping into grid lockup | `sfx:swoosh` + `sfx:click` |

---

## 3. Pixel-to-Vector Conversion Rules (`pixel2motion` Workflow)

When given a raster PNG/JPG logo instead of clean SVG:
1. **Minimize anchor points**: Trace into clean geometric primitives (`<circle>`, `<rect>`, `<path>` with smooth cubic Béziers `C`) — aim for **≤ 30 nodes**, never auto-traced jagged 2,000-node polygons.
2. **Separate semantic groups**: Split `<g id="mark-outer">`, `<g id="mark-inner">`, `<g id="wordmark">` so each layer animates with staggered choreography rather than moving as one dead brick.
3. **Preserve exact brand proportions**: Match viewBox padding, stroke caps, and official hex colors verbatim.
4. **Always render both variants**:
   - **Full stage MP4** on official brand background (`arcamotion render logo.html -f 60 -q high -o logo.mp4`).
   - **Transparent overlay MOV/WebM** (`arcamotion render logo.html --alpha -f 60 -o logo_alpha.mov` with `background: transparent` on `html, body, #stage`) so editors can drop the sting onto any video timeline.
