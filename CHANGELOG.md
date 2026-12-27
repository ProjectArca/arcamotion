# Changelog

## [0.1.0] - 2026-12-28

First public release of **ArcaMotion** — native headless HTML5/CSS3/SVG/Canvas 2D/GSAP/HyperFrames motion-graphics video renderer written in Arca.

### Added
- **Pure-Arca Motion Engine (`src/`):**
  - HTML5/SVG tokenizer & DOM tree, CSS3 cascade/specificity/`@font-face`/`@keyframes`, Block/Flex/Grid/Absolute/Transform layout, and layout auditor (`arcamotion check`).
  - Display-list scene graph (`src/gfx/scene.arca`) with frame-hash caching and `128×64` dirty-tile tracking.
  - Multi-core `rota` chunk scheduler with content-addressed `shelf` incremental piece cache.
  - JavaScriptCore (`pkg/jsc`) + GSAP + Canvas 2D deterministic `seek(t)` bridge with zero-allocation diff cursor.
- **Real CSS `filter: blur(R)` & `backdrop-filter: blur(R)`:**
  - Downsampled 3-pass Kovesi Gaussian blur layers (`blur_layer_begin`/`end`) preserving 99.7% light energy across `mix-blend-mode: screen` glows.
  - Inverse-Jacobian transformed rounded-rect SDF `backdrop-filter: blur(R)` for frosted glassmorphism cards.
  - CSS spec outer `box-shadow` border-box cutout with fast interior span skip.
- **Native `<audio>` Multi-Track Muxing:**
  - Discovers `<audio src="..." data-start="..." data-volume="...">` in HTML compositions and muxes synced AAC 192 kbps stereo audio via FFmpeg `adelay` + `amix`.
- **Encoder Matrix & Hardware Acceleration:**
  - `mp4` (`libx264` default, `--hw` / `--videotoolbox` Apple VideoToolbox HW, `h265`), `webm`, `mov` (ProRes), `gif`, `png-sequence`, plus zero-FFmpeg pure-Arca `--native` H.264 Baseline draft encoder.
- **Benchmarks & Showcase Reel:**
  - 8s / 600-frame (`1920×1080 @ 75fps`) CPU & HW benchmark suite comparing ArcaMotion vs BloodMotion 0.4.0, HyperFrames 0.10.79, and `fframes 1.5.0`.
  - 14s `1080p60` showcase reel (`bench/benchmark-showcase/`) with synthesized 48 kHz stereo SFX (`gen_audio.py`), rendered natively by ArcaMotion.
