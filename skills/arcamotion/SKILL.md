---
name: arcamotion
description: Core skill for ArcaMotion — the native, zero-Chromium universal motion graphics engine (~466 KB binary). Use when rendering HTML5/CSS3/GSAP/WAAPI, SVG2 + SVG <filter> DAG, CSS 3D, WebGL2 (GLSL ES 3.00), standalone .svg, Lottie .json, Remotion-style compositions, timed captions, transparent alpha overlays, batch render farms, or procedural sound effects.
---

# ArcaMotion — Core Engine Skill

ArcaMotion renders motion-graphics projects directly to MP4, WebM (alpha), ProRes 4444 (alpha), GIF, WebP, or PNG sequences with **zero Chromium** and sub-second cold start.

## Command Reference

```sh
arcamotion doctor                                         # inspect raster, WebGL2, JS engine, ffmpeg
arcamotion check index.html [--json]                      # fail on JS errors & missing assets; warn on unsupported CSS
arcamotion snapshot index.html --at 0,2,5 -o preview      # instant PNG stills for visual QA
arcamotion render index.html -o film.mp4 -f 60 -q high    # parallel chunk render + incremental cache
arcamotion render overlay.html --alpha -o overlay.mov     # ProRes 4444 alpha (or .webm VP9 alpha)
arcamotion render scene.svg -o out.mp4                    # standalone FFrames-style SVG2
arcamotion render anim.json -o out.mp4                    # standalone Lottie v5 JSON
arcamotion render tpl.html --batch jobs.jsonl             # parallel parametric batch render farm
arcamotion sfx list                                       # list 12 built-in 48kHz stereo SFX presets
arcamotion sfx gen whoosh -d 0.8 -o whoosh.wav            # synthesize procedural SFX WAV
arcamotion skills install [--agent all|claude|cursor|codex|antigravity|opencode|project]
```

## Deterministic Composition Contract

Every composition is a pure function of time `t` (seconds) so multi-core chunk workers can render any frame in any order:

```html
<!doctype html>
<html>
<head>
  <style>
    * { margin: 0; padding: 0; box-sizing: border-box; }
    html, body { width: 1920px; height: 1080px; overflow: hidden; background: #0b0b12; color: #f4f1ea; }
  </style>
</head>
<body>
  <div id="root" data-composition-id="main" data-width="1920" data-height="1080" data-fps="60" data-duration="10">
    <div class="scene" data-start="0" data-duration="5">...</div>
    <video src="broll.mp4" data-start="2" data-trim-start="0.5" muted></video>
    <track src="captions.vtt">
    <audio src="sfx:whoosh" data-start="0.0" data-duration="0.7" data-volume="0.8" data-fx="reverb=0.3"></audio>
  </div>
  <script>
    window.film = { duration: 10, seek(t) { /* deterministic state at time t */ } };
    window.film.seek(0);
  </script>
</body>
</html>
```

## Native Capabilities
- **Animation drivers**: `window.film.seek(t)`, `window.__timelines`, GSAP `gsap.timeline()`, WAAPI `el.animate()`, CSS `@keyframes`, `window.Remotion` shim, Lottie v5 JSON.
- **Visual layers**: CSS Flexbox/Grid/inline, `font:` shorthand, `clip-path: inset(...)`, `backdrop-filter: blur()`, `filter: blur()`, sprite `background-image`/`size`/`position`, directional borders, CSS 3D (`perspective`, `rotateX/Y/Z`, `translate3d`, `preserve-3d`, `backface-visibility`), SVG `<filter>` DAG (`feGaussianBlur`, `feColorMatrix`, `feOffset`, `feComposite`, `feMerge`, `feTurbulence`, `feDisplacementMap`), Canvas 2D + `Path2D`, Headless WebGL2 (GLSL ES 3.00).
- **Audio & Media**: `<audio>` multi-track muxing (`data-trim-start/end`, `data-fade-in/out`, `data-loop`, `data-volume`, `data-fx`), 12 inline procedural `sfx:<preset>` voices, `<video>` frame sync, `<track>` `.srt`/`.vtt` captions, `window.__arca_audio_peaks(src, buckets)`.

## Standard QA Loop (Never Deliver Unverified)
1. Run `arcamotion check index.html` — must exit `0` with zero `JS_ERROR` or `MISSING_IMAGE`.
2. Run `arcamotion snapshot index.html --at 0.5,2,5,8 -o /tmp/qa` and visually inspect every still.
3. Render final output with `arcamotion render index.html -o out.mp4` and verify streams with `ffprobe`.

## Deep References & Starter Template

- [references/engine-api.md](references/engine-api.md) — Full CLI flag matrix, deterministic DOM/Canvas/WebGL2/SVG/Lottie runtime contract, audio attributes, and QA diagnostics.
- [templates/starter.html](templates/starter.html) — Verified minimal 1080p60 composition with `window.film.seek(t)`, `--variables`, and inline procedural SFX.
