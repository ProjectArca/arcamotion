# Changelog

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
