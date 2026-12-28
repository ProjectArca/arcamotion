---
name: arcamotion
description: Render headless motion graphics videos without Chromium using ArcaMotion (HTML/CSS3/GSAP/WAAPI, SVG Filters, CSS 3D, WebGL2, standalone SVG, Lottie JSON, Remotion shim, captions, alpha export, and procedural SFX).
---

# ArcaMotion — Universal Native Motion Graphics Engine

ArcaMotion renders HTML5, CSS3, SVG2, Canvas 2D, WebGL2, standalone `.svg`, and Lottie `.json` compositions straight to MP4, WebM (alpha), ProRes 4444 (alpha), GIF, WebP, or PNG sequences with **zero Chromium**.

## Quick Commands

```sh
arcamotion doctor                              # check raster, webgl2, js engine, ffmpeg
arcamotion check index.html [--json]           # validate JS errors, assets, unsupported CSS
arcamotion snapshot index.html --at 0,2,5 -o s # fast PNG frame preview
arcamotion render index.html -o film.mp4 -f 60 # multi-core parallel render + cache
arcamotion render lower-third.html --alpha -o overlay.mov
arcamotion render scene.svg -o out.mp4         # standalone FFrames-style SVG2
arcamotion render anim.json -o out.mp4         # standalone Lottie v5 JSON
arcamotion render tpl.html --batch jobs.jsonl  # parallel batch render farm
arcamotion sfx list                            # list built-in procedural SFX presets
arcamotion sfx gen whoosh -d 0.8 -o whoosh.wav # synthesize 48kHz stereo SFX WAV
arcamotion skills install                      # install all 11 motion skills to AI agents
```

## Composition Format (HyperFrames-compatible)

```html
<div id="root" data-composition-id="main" data-width="1920" data-height="1080" data-fps="60" data-duration="10">
  <div class="scene" data-start="0" data-duration="5">...</div>
  <video src="broll.mp4" data-start="2" data-trim-start="1.0" muted></video>
  <track src="captions.vtt">
  <audio src="sfx:whoosh" data-start="0.0" data-duration="0.8" data-volume="0.8" data-fx="reverb=0.3"></audio>
  <audio src="sfx:impact" data-start="1.0" data-duration="1.2" data-volume="0.9"></audio>
  <audio src="music.wav" data-start="0" data-fade-in="0.5" data-fade-out="1.0" data-volume="0.6"></audio>
</div>
```

## Built-in Procedural SFX Presets (`sfx:<preset>`)
`whoosh`, `swoosh`, `pop`, `click`, `impact`, `subdrop`, `chime`, `shimmer`, `riser`, `pad`, `glitch`, `typewriter`.
Optional DSP chain via `data-fx="..."`: `lowpass=Hz`, `highpass=Hz`, `saturate=drive`, `bitcrush=bits`, `delay=sec`, `reverb=mix`, `compress`.

## Supported Engines & APIs
- **CSS3 & Layout**: Flexbox, Grid, inline/inline-block, `font:` shorthand, `@keyframes`, CSS variables, `clip-path: inset(...)`, `backdrop-filter: blur()`, `filter: blur()`, `background-image: url()` sprites, directional borders, CSS 3D (`perspective`, `rotateX/Y/Z`, `translate3d`, `preserve-3d`, `backface-visibility`).
- **SVG2 & Filters**: `feGaussianBlur`, `feColorMatrix`, `feOffset`, `feComposite`, `feMerge`, `feTurbulence`, `feDisplacementMap`, `text-anchor`, vector paths.
- **Canvas 2D & WebGL2**: Full Canvas 2D + `Path2D`, native headless WebGL2 (GLSL ES 3.00, instancing, textures from `<img>` and 2D `<canvas>`).
- **Animation & Reactivity**: GSAP, WAAPI (`el.animate()`), `window.film.seek(t)`, `window.Remotion` shim (`useCurrentFrame`, `interpolate`, `spring`), `window.__arca_audio_peaks(src, buckets)`.
