# ArcaMotion Examples

Every skill in [`skills/`](../skills/README.md) has a self-contained, zero-warning runnable example here. Validate any example with `arcamotion check` or render straight to MP4 / transparent ProRes / WebM:

```sh
arcamotion check examples/<name>/index.html
arcamotion snapshot examples/<name>/index.html --at 1.5,3.0 -o preview
arcamotion render examples/<name>/index.html -o out.mp4
```

## Skill-to-Example Matrix (All 19 Skills Covered)

| Example | Skill Demonstrated | Highlights & Render Command |
|---|---|---|
| [`grill-comic-reel/`](grill-comic-reel/index.html) | `arca-grill-composer`, `arca-viral-hooks`, `arca-captions-subtitles` | **9:16 45s Short Reel**: `comic-ink` halftone + `fake-ui` hook + 8-step `story-circle` + radial speedlines + `kinetic-type` Word Slam captions |
| [`v030-release-story/`](v030-release-story/index.html) | `arca-grill-composer`, `arca-svg-filters`, `arca-sound-design` | **9:16 24s Character Short Story + Explainer**: Raka & Arca-Bot characters + live SVG gooey metaball & EQ explainer + 14-track procedural SFX |
| [`hello-keyframes/`](hello-keyframes/index.html) | `arcamotion` | CSS `@keyframes` + inline SVG (`1280×720 @ 30fps`) |
| [`motion-cards/`](motion-cards/index.html) | `arcamotion` | GSAP timeline + staggered glassmorphism cards (`1920×1080 @ 60fps`) |
| [`audio-sfx/`](audio-sfx/index.html) | `arca-sound-design` | External WAV multi-track `<audio>` muxing (`bed.wav` + `chime.wav`) |
| [`animation-principles/`](animation-principles/index.html) | `arca-animation-principles` | Anticipation crouch, volume-conserving squash & stretch, parabolic arc, under-damped spring settle |
| [`shot-cards-reel/`](shot-cards-reel/index.html) | `arca-shot-cards` | 4-beat modular shot-card reel: masked slam, bento pop, `clip-path` split wipe, metric lockup |
| [`explainer-hype/`](explainer-hype/index.html) | `arca-explainer-video` | High-energy 10s beat-locked promo with staggered stat cards and procedural `sfx:*` cues |
| [`product-launch/`](product-launch/index.html) | `arca-product-launch` | Multi-act developer launch film: friction hook, live typed CLI terminal, benchmark bars, repo CTA |
| [`art-motion-editorial/`](art-motion-editorial/index.html) | `arca-art-motion` | Vox / Ink Press warm newsprint grammar, Swiss rules, highlighter sweep, SVG film grain, slow push-in |
| [`kinetic-typography/`](kinetic-typography/index.html) | `arca-kinetic-typography` | Masked baseline rises, chromatic RGB beat slam, tracking compression, beat-synced color inversion |
| [`data-charts/`](data-charts/index.html) | `arca-data-charts` | Exact SVG bar chart + Canvas 2D OHLC candlestick feed + parametric `--variables` override |
| [`logo-motion/`](logo-motion/index.html) | `arca-logo-motion` | Minimal SVG mark, 20:50:30 blueprint draw-on -> solid fill -> diagonal specular glint + SFX |
| [`svg-filters-goo/`](svg-filters-goo/index.html) | `arca-svg-filters` | Native C SVG `<filter>` DAGs: liquid metaball goo, animated chromatic RGB split, double neon bloom |
| [`lower-thirds-alpha/`](lower-thirds-alpha/index.html) | `arca-lower-thirds` | Transparent `--alpha` broadcast speaker nameplate (`--alpha --format mov --codec prores`) + `--variables` |
| [`talking-head-broll/`](talking-head-broll/index.html) | `arca-talking-head-broll` | 3-layer behind-subject depth sandwich + transcript-synced floating B-roll card + caption pill |
| [`creative-coding-canvas/`](creative-coding-canvas/index.html) | `arca-creative-coding` | Seeded pure `f(t)` Canvas 2D: spotlight beam, spinning vinyl, Chladni standing waves, swimming koi |
| [`webgl2-3d-showcase/`](webgl2-3d-showcase/index.html) | `arca-3d-webgl` | Native headless WebGL2 GLSL ES 3.00 fragment shader + CSS 3D `preserve-3d` orbiting card ring |
| [`remotion-compat/`](remotion-compat/index.html) | `arca-remotion-compat` | Zero-Chromium `window.Remotion` shim (`registerComposition`, `spring`, `interpolate`, `Easing`) |
| [`sound-design-studio/`](sound-design-studio/index.html) | `arca-sound-design` | 4-layer zero-asset procedural SFX + `data-fx` DSP chain (`pad`, `whoosh`, `glitch`, `riser`, `impact`, `subdrop`, `chime`) |

## Special Render Commands

```sh
# Transparent ProRes 4444 alpha overlay (Premiere / DaVinci Resolve / Final Cut Pro)
arcamotion render examples/lower-thirds-alpha/index.html --alpha --format mov --codec prores \
  --variables '{"name":"Maya Lin","role":"Staff Systems Engineer","accent":"#f59e0b"}' \
  -o lower_third.mov

# Parametric chart render with custom JSON dataset
arcamotion render examples/data-charts/index.html \
  --variables '{"title":"2026 Adoption","bars":[30,52,78,104,136,180]}' \
  -o adoption_chart.mp4
```
