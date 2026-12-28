# Changelog

## [0.3.0] - 2026-12-28

Universal Motion Engine parity release: real DOM/template/SVG/Path2D runtime, native SVG `<filter>` DAGs, CSS 3D `preserve-3d` depth sorting, native headless WebGL2 (macOS CGL + Linux EGL/GLESv3), standalone `.svg` & Lottie `.json`, timed `<track>` captions, `--alpha` ProRes 4444 / WebM VP9 export, `--batch` render farm, `window.Remotion` shim, 48 kHz procedural SFX + DSP chain, and a 19-skill AI Agent Skills Collection.

### Added
- **Full DOM & HyperFrames Compatibility (CR-14..CR-16):** Real `<template>.content`, `firstElementChild`, `element.children`, HTML entity decoding, SVG/Path2D live DOM sync, `arcamotion check` failing hard on `JS_ERROR` (exit 1), and cross-chunk JS error deduplication.
- **Wave 1 — Rich CSS, Media & WAAPI:** CSS sprite `background-image`/`size`/`position`, directional borders & CSS triangles, `<pre>` multiline newlines, frame-accurate `<video>` layer (`data-start`, `data-trim-start`), `object-fit`, Web Animations API (`el.animate()`), and Linux WebP fallback.
- **Wave 2 — Native SVG `<filter>` DAG & CSS 3D (`arca_svg_filter.c`, `arca_3d.c`):** Real pixel-buffer SVG filter graphs (`feGaussianBlur`, `feColorMatrix`, `feOffset`, `feComposite`, `feMerge`, `feTurbulence`, `feDisplacementMap`, `feDropShadow`, `feMorphology`, `feFlood`, `feBlend`) plus projective CSS 3D transforms (`perspective`, `transform-style: preserve-3d`, `backface-visibility`, depth sorting).
- **Wave 3 — Native Headless WebGL2 (`arca_webgl.c`):** Full GLSL ES 3.00 offscreen FBO engine with hardware instancing (`drawArraysInstanced`) via macOS built-in CGL OpenGL Core and Linux zero-link-dep `dlopen` surfaceless EGL/GLESv3 (GPU or Mesa `llvmpipe`).
- **Wave 4–5 — Universal Formats & Automation:** Standalone `.svg` & Lottie v5 `.json` input, `.srt`/`.vtt` `<track>` captions, `--alpha` transparent ProRes 4444 (`.mov`) & VP9 (`.webm`) export, `--batch jobs.jsonl` parametric render farm, built-in `window.Remotion` shim, and `window.__arca_audio_peaks(src, buckets)`.
- **Procedural 48 kHz SFX Synthesizer & DSP Chain (`arca_sound_fx.c`):** 12 built-in motion-graphics SFX presets (`whoosh`, `swoosh`, `pop`, `click`, `impact`, `subdrop`, `chime`, `shimmer`, `riser`, `pad`, `glitch`, `typewriter`) usable inline (`<audio src="sfx:whoosh" data-fx="lowpass=1800;reverb=0.35;compress;limit">`) or via `arcamotion sfx gen`.
- **19-Skill AI Agent Collection (`arcamotion skills install`):** Curated, zero-bloat 19-skill collection (`54` files with 32 deep `references/` & 3 verified HTML `templates/`), including the 12-dimension `arca-grill-composer`, `arca-viral-hooks`, and `arca-captions-subtitles`. Bundled inside release archives for offline install into Claude Code, Cursor, Codex, Antigravity, OpenCode, or `.agents/skills`.
- **18 Verified Examples & Clean `bench/`:** Added 15 new runnable examples covering all 19 skills (including the `9:16` 45s `comic-ink` `examples/grill-comic-reel/`) and cleaned `bench/` to benchmark scripts and reports only.

## [0.2.1] - 2026-12-28

Tool trustworthiness, cache correctness, CSS diagnostics & CLI ergonomics release (addressing real-world Linux review feedback CR-8 through CR-13).

### Fixed & Added
- **Content-Addressed Cache Invalidation (CR-8):** Chunk cache keys now hash the full HTML source, linked CSS files, `--variables` JSON, asset sizes/mtimes (`<img>`, `<script>`, `<audio>`, `@font-face`), and CRF — eliminating silent stale-cache hits after CSS or asset edits. Reused cached chunks now print an explicit notice.
- **`white-space` Support & Unsupported CSS Warnings (CR-9):**
  - Added full layout & paint support for `white-space: nowrap`, `pre`, `pre-wrap`, and `pre-line`, and fixed intrinsic box width measurement to account for `text-transform` (`uppercase`/`lowercase`) so multi-word badges/pills no longer wrap or overflow.
  - `arcamotion check` now audits stylesheets and inline styles and emits `[warn] UNSUPPORTED_CSS` for any unrecognized CSS property instead of silently ignoring it.
- **Safe Subcommand `--help` & Argument Validation (CR-10):** `arcamotion render --help`, `check --help`, `snapshot --help`, `cache --help`, and `doctor --help` now print subcommand-specific usage and exit `0` without writing files. Unknown flags and missing/non-existent input paths fail cleanly with exit code `1`.
- **Cache Hygiene & `arcamotion cache` Subcommand (CR-11):** Automatically deletes temporary `concat_*.txt` files (and temporary chunks when `--no-cache` is used). Added `arcamotion cache stats [dir]` and `arcamotion cache clean [dir]`.
- **Complete Reference Documentation (CR-12):** Added [`docs/reference.md`](docs/reference.md) documenting the supported CSS subset, all CLI render flags (with `--variables` parametric example), caching, and performance profile.
- **Stripped Release Binaries & glibc Floor (CR-13):** CI release workflow now strips `linux-x86_64` and `darwin-arm64` release binaries, and `README.md` documents the `glibc >= 2.35` (Ubuntu 22.04+) requirement for prebuilt Linux binaries.

## [0.2.0] - 2026-12-28

Full **Linux (`x86_64` & `aarch64`) + macOS Apple Silicon** cross-platform release (completing CR-4 alongside CR-1 through CR-7).

### Added
- **Portable Linux Raster & Font Engine (`pkg/raster/csrc/arca_font_linux.c`, CR-4):**
  - Embedded single-header `stb_truetype`, `stb_image`, and `stb_image_write` (zero extra `apt` dev libraries required).
  - Automatic Linux system TrueType font discovery (`/usr/share/fonts`, `/usr/local/share/fonts`) for `sans-serif`, `serif`, and `monospace` across regular & bold weights, plus custom `@font-face` registration, UTF-8 subpixel rendering, kerning, and LRU glyph-run caching.
- **Embedded QuickJS-NG JavaScript Engine (`pkg/jsc/csrc/arca_jsc_quickjs.c`, CR-4):**
  - Vendored minimal **QuickJS-NG `v0.19.0`** (4 C files, MIT) implementing the full `pkg/jsc` interface (`console`, `__arca_read_file`, `__arca_gc`, cached `__arca_seek`) so GSAP timelines and Canvas 2D compositions run natively on Linux.
- **Dynamic Backend Reporting in `arcamotion doctor` (CR-6):**
  - Exports `raster_backend_info()` and `jsc_backend_info()` so `doctor` and `doctor --json` accurately report the live platform backend on both macOS and Linux.
- **Cross-Platform CI & Release Workflow (`.github/workflows/ci-release.yml`):**
  - Automated build, `arca pkg audit`, `doctor`, `snapshot`, and MP4 render tests (`examples/audio-sfx/` + `examples/motion-cards/` GSAP) on both `ubuntu-latest` (`linux-x86_64`) and `macos-14` (`darwin-arm64`), publishing both archives to GitHub Releases.

## [0.1.1] - 2026-12-28

Developer ergonomics & clean-clone buildability release (addressing first external user feedback CR-1 through CR-7).

### Fixed & Improved
- **Self-Contained Clean-Clone Build (CR-1):** Vendored `pkg/raster` and `pkg/jsc` inside the repository (`pkg/`) and updated `arca.toml` to local repo-relative paths so a clean clone builds with zero external workspace paths.
- **Explicit Platform & Runtime Requirements (CR-2, CR-5):** Added a top-level **Requirements** section to `README.md` stating macOS Apple Silicon (`darwin/arm64`) support, Linux/Windows roadmap status, `ffmpeg` runtime requirements, and `--native` zero-FFmpeg draft mode tradeoffs.
- **Consistent Arca Version Across Repo (CR-3):** Standardized all manifests (`arca.toml`, `pkg/*/arca.toml`), CLI banners (`--version`, `doctor`), examples, and `README.md` to **Arca `0.2.0`**.
- **Actionable `doctor` Diagnostics (CR-6):** `arcamotion doctor` now reports real `"ok"` status in `--json` mode and provides concrete next-step guidance when `raster`, `JavaScriptCore`, or `ffmpeg` checks fail. Also added `--hw` to `--help` usage output.
- **Multi-Track Audio Example (CR-7):** Added [`examples/audio-sfx/`](examples/audio-sfx/index.html) (`index.html`, `gen_audio.py`, `bed.wav`, `chime.wav`) demonstrating multi-track `<audio data-start="..." data-volume="...">` muxing out of the box.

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
