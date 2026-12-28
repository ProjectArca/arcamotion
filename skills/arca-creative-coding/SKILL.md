---
name: arca-creative-coding
description: Build procedural Canvas 2D, SVG, and generative motion-graphics pieces in ArcaMotion — including particle fields, terminal CLI typers, swinging spotlights, vinyl record marquees, procedural organic motion, and audio-reactive visualizers. Consolidated from javascript-animation, claude-typer, light-spotlight-render, procedural-fish-render, printed-curtain-render, remotion-vinyl-player, and wechat-2d-render.
---

# ArcaMotion — Creative Coding & Procedural Canvas 2D

Author self-contained generative and procedural motion pieces using ArcaMotion's fast Canvas 2D + `Path2D` + SVG engine — zero browser needed, deterministic at any frame `t`.

## Deterministic Rules for Generative Motion
1. **Pure `f(t)` evaluation**: compute particle trajectories, waves, cloth strands, and organic swimmers directly from time `t` (or pre-bake physics once at boot for `0..duration` and sample with interpolation in `seek(t)`).
2. **Seeded PRNG only**: never call `Math.random()`. Use a deterministic Mulberry32 generator seeded with a fixed integer.
3. **Audio reactivity**: call `window.__arca_audio_peaks('track.wav', 120)` once at load to get deterministic normalized amplitudes (`0..1`) for every time slice!

## Ready-to-Use Procedural Motifs

| Motif | Core ArcaMotion Technique |
| --- | --- |
| **Particle Text / Swarm (5,000+ pts)** | Sample target coordinates into typed arrays; batch streaks by color into `new Path2D()` groups (`moveTo`/`lineTo`) and draw with `ctx.stroke(path2d)`. |
| **CLI / Code Typer Demo** | Monospace `<pre>` window with progressive substring slice `cmd.slice(0, Math.floor(p * cmd.length))`, blinking caret, syntax-highlighted spans, and `<audio src="sfx:typewriter">`. |
| **Swinging Spotlight Reveal** | Dark canvas + radial gradient light cone driven by damped pendulum angle `theta(t) = A * sin(w * t)`, illuminating bold display typography inside the cone. |
| **Vinyl Record & Marquee Player** | Rotating concentric disc (`rotate(t * 90deg)`), central album art clipped circularly, tonearm pivot, and infinite scrolling track-title marquee (`translateX(-(t * speed % loopW))`). |
| **Organic Swimmer / Spine Physics** | N-segment parametric spine driven by traveling sine wave `sin(k * seg - w * t)` with tapered silhouette drawn via smooth `Path2D` / SVG path. |
| **Strand Curtain / Ribbon Field** | Vertical/horizontal strip grid perturbed by Perlin/trig wave displacement with sliced image coordinates (`background-position` or Canvas `fillRect` strips). |
| **Audio-Reactive Spectrum** | Map `window.__arca_audio_peaks(src, N)` smoothly across time `t` to drive bar heights, radial pulse rings, and subtle camera kick. |

## Build & Verify
```sh
arcamotion check sketch.html
arcamotion snapshot sketch.html --at 0.5,2.0,4.0 -o /tmp/sketch_qa
arcamotion render sketch.html -f 60 -q high -o sketch.mp4
```

## Deep References

- [references/procedural-motifs.md](references/procedural-motifs.md) — Deterministic seeded PRNG plus 7 full procedural Canvas 2D motifs (volumetric spotlight, spinning vinyl turntable, printed cloth wave, swimming spine fish, audio-reactive spectrum via `__arca_audio_peaks`, CLI streaming typer, and Chladni standing waves).
