# ArcaMotion Engine API & Capabilities Reference

## CLI Commands & Flags
- `arcamotion render <dir|page.html|scene.svg|anim.json> [options]`
  - `-o, --output <path>`: target file (`.mp4`, `.webm`, `.mov`, `.gif`, `.webp`, or directory for `png-sequence`).
  - `-f, --fps <N>`: override composition FPS (default: `data-fps` or `30`).
  - `-q, --quality <tier>`: `draft` (CRF 28, ultrafast), `looks` (CRF 24), `standard` (CRF 20), `high` (CRF 16), `delivery` (CRF 14).
  - `--format <fmt>`: `mp4 | webm | mov | gif | webp | png-sequence`.
  - `--codec <name>`: `h264 | h265 | vp9 | prores | h264_videotoolbox`.
  - `--alpha` / `--transparent`: preserve alpha channel (ProRes 4444 `yuva444p12le` for `.mov`; VP9 `yuva420p` for `.webm`).
  - `--hw` / `--videotoolbox`: Apple VideoToolbox hardware H.264 encoder (macOS).
  - `--native`: built-in zero-FFmpeg pure-Arca H.264 Baseline draft encoder.
  - `--resolution <WxH|4k|1080p|720p|480p>`: override stage dimensions.
  - `--start <sec> --end <sec>`: render a sub-range.
  - `-w, --workers <N>`: parallel chunk workers (default: CPU cores, max 16).
  - `--no-cache`: bypass `.arcamotion-cache` content-addressed chunk cache.
  - `--variables <JSON>` / `--variables-file <path>`: inject into `window.__variables` and `window.HF_VARIABLES`.
  - `--batch <jobs.jsonl>`: render N rows (`{"output":"...","...vars"}`) sequentially/cached.
  - `--quiet` / `--json`: machine-readable output.
- `arcamotion check <input> [--start S] [--json]`: boots JS + runs `seek(start)` + audits `JS_ERROR`, `MISSING_IMAGE`, `OFF_CANVAS`, and `UNSUPPORTED_CSS`. Exits `1` on errors.
- `arcamotion snapshot <input> --at 0,1.5,3 [-o prefix]`: fast still PNG frames for visual QA.
- `arcamotion sfx <list|gen> [preset] [-d sec] [-o out.wav]`: 48kHz stereo procedural SFX synthesizer.
- `arcamotion skills <list|install> [--agent all|claude|cursor|codex|antigravity|opencode|project]`.
- `arcamotion cache <stats|clean> [dir]` and `arcamotion doctor [--json]`.

## Supported HTML & Media Tags
- Root metadata: `data-composition-id`, `data-width`, `data-height`, `data-fps`, `data-duration`, `data-start`.
- Timed elements: `data-start`, `data-duration` automatically toggle `display: none` outside `[start, start+duration]`.
- `<img src="...">`: PNG, JPEG, BMP, TGA, WebP (native ImageIO on macOS, `stb_image` + FFmpeg fallback on Linux); supports `object-fit: fill|cover|contain`.
- `<video src="..." data-start="0" data-trim-start="0" data-playback-rate="1" muted>`: frame-accurate FFmpeg RGBA streaming + auto audio muxing unless `muted`.
- `<audio src="file.wav|sfx:<preset>" data-start="0" data-duration="1" data-trim-start="0" data-trim-end="0" data-fade-in="0" data-fade-out="0" data-volume="1.0" data-loop="false" data-fx="...">`.
- `<track src="subs.srt|subs.vtt">`: native timed caption overlay rendering.
- `<svg>`, `<canvas>` (2D + `Path2D` + WebGL2 GLSL ES 3.00), `<template>` (`.content.firstElementChild`), `<pre>`, inline & external `<script>`, `<style>`, `<link rel="stylesheet">`.

## Supported CSS3 & Layout Matrix
- **Layout**: `block`, `flex`, `inline-flex`, `grid` (`grid-template-columns`), `inline`, `inline-block`, `none`; `position: static|relative|absolute|fixed`; `inset`, `top/right/bottom/left`, `width/height`, `padding*`, `margin*`, `gap`, `flex-grow`, `align-items`, `align-self`, `justify-content`, `z-index`, `overflow: hidden|clip`.
- **Typography**: `@font-face` (`.ttf`/`.otf`), `font:` shorthand (`weight size/lh family`), `font-family`, `font-size`, `font-weight`, `line-height`, `letter-spacing`, `text-align`, `text-transform`, `white-space: normal|nowrap|pre|pre-wrap|pre-line`.
- **Visuals**: `background`, `linear-gradient()`, `radial-gradient()`, `background-image: url()`, `background-size` (`cover`, `contain`, `W% H%` sprite atlas), `background-position`, `border`, `border-top/right/bottom/left` (including CSS triangles), `border-radius`, `box-shadow`, `opacity`, `visibility`, `mix-blend-mode`, `clip-path: inset(...)`.
- **Filters & 3D**: `filter: blur() brightness() contrast() saturate() grayscale() invert()`, `backdrop-filter: blur()`, `transform` (`translate/X/Y/Z/3d`, `scale/X/Y/3d`, `rotate/X/Y/Z`, `perspective()`), `transform-origin`, `perspective`, `perspective-origin`, `transform-style: preserve-3d`, `backface-visibility`.
- **Animation**: CSS `@keyframes`, GSAP timelines, WAAPI `el.animate()`, `window.film.seek(t)`, `window.Remotion`, Lottie v5 JSON.
