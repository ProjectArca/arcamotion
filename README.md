# ArcaMotion

Native, headless HTML5 / CSS3 / SVG / Canvas 2D / GSAP / HyperFrames motion-graphics video renderer written in **Arca `0.3.0`** — with real `filter: blur()`, `backdrop-filter: blur()`, CSS outer `box-shadow` cutouts, native `<audio>` multi-track muxing, and zero Chromium/browser runtime overhead.

![ArcaMotion vs BloodMotion vs HyperFrames Benchmark](bench/benchmark-overview.png)

## Requirements

- **Supported Platforms:**
  - **macOS Apple Silicon (`darwin/arm64`):** ARM64 NEON SIMD + CoreText + ImageIO (`pkg/raster`) and `JavaScriptCore.framework` (`pkg/jsc`). Supports both `libx264` and Apple VideoToolbox (`--hw`).
  - **Linux (`x86_64` & `aarch64`):** Portable C/NEON rasterizer + `stb_truetype` / `stb_image` (`pkg/raster`, auto-discovers system TrueType fonts under `/usr/share/fonts`) and embedded **QuickJS-NG** (`pkg/jsc`). Prebuilt release binaries are stripped and require **`glibc >= 2.35`** (Ubuntu 22.04+, Debian 12+, Fedora 36+; older distros can build from source with Arca `0.3.0` + `gcc`/`clang` + `-lm -lpthread`).
    - **Optional WebGL2 on Linux:** 2D/HTML/CSS/SVG/Canvas renders need zero GPU libraries. For `getContext('webgl2')` compositions, install Mesa EGL/GLES runtime libraries (`sudo apt-get install libegl1 libgles2 libgl1-mesa-dri` on Debian/Ubuntu, `sudo dnf install mesa-libEGL mesa-libGLES` on Fedora/RHEL, or `sudo pacman -S mesa` on Arch). If absent, `arcamotion doctor`, `check`, and `render` emit an explicit `WEBGL2_UNAVAILABLE` guidance warning instead of failing silently.
  - **Windows:** Experimental / stubs only (not yet supported for production rendering).
- **Compiler (build from source):** **Arca `0.3.0`** (`arca --version` → `0.3.0`), matching `arca = "0.3.0"` in `arca.toml` and `arcamotion --version`. Download from [ProjectArca/arca releases](https://github.com/ProjectArca/arca/releases) (or download a prebuilt macOS/Linux binary directly from [ArcaMotion releases](https://github.com/ProjectArca/arcamotion/releases)).
- **Runtime (`ffmpeg`):** `ffmpeg` on `PATH` (`brew install ffmpeg` on macOS, `sudo apt-get install ffmpeg` on Debian/Ubuntu) is required for default `libx264`, `--hw` (VideoToolbox), `h265`, `webm`, `mov`, `gif`, and `<audio>` track muxing.
  - **Without `ffmpeg`:** pass `--native` to use the built-in pure-Arca H.264 Baseline draft encoder (zero external tools, video-only, intended for fast offline drafts rather than final delivery quality).

## Quick Start

All first-party native adapters (`pkg/raster` and `pkg/jsc`) are vendored inside this repository so a clean clone builds out of the box on both **macOS** and **Linux**:

```sh
# 1. Build from a clean clone (requires Arca 0.3.0)
arca build --backend=c -O3 -o build/arcamotion src/main.arca

# 2. Verify environment (raster, JS engine, ffmpeg)
./build/arcamotion doctor

# 3. Render an example with CSS keyframes + multi-track <audio> SFX
./build/arcamotion render examples/audio-sfx/index.html -o audio_demo.mp4

# 4. Render GSAP motion cards (JavaScriptCore on macOS, QuickJS-NG on Linux)
./build/arcamotion render examples/motion-cards/index.html -o motion_cards.mp4

# 5. Export still PNG snapshots before a full render
./build/arcamotion snapshot examples/audio-sfx/index.html --at 0.5,1.2,2.5 -o preview

# 6. Inspect or clean the chunk cache (.arcamotion-cache/ — add to .gitignore)
./build/arcamotion cache stats examples/audio-sfx
./build/arcamotion cache clean examples/audio-sfx

# 7. Optional: Apple VideoToolbox hardware acceleration (macOS)
./build/arcamotion render examples/motion-cards/index.html -f 60 --hw -o out.mp4
```

> **Full Reference:** See [`docs/reference.md`](docs/reference.md) for the complete **Supported CSS** matrix, all CLI flags (including `--variables` parametric renders), cache invalidation rules, and honest performance expectations.

### Examples

All **19 ArcaMotion Agent Skills** ship with dedicated, verified runnable examples under [`examples/`](examples/README.md), including:

- [`examples/grill-comic-reel/`](examples/grill-comic-reel/index.html) — **12-Dimension Grill Composer (`9:16` 45s)**: `comic-ink` halftone, `fake-ui` hook, 8-step `story-circle`, `speedlines`, `kinetic-type` Word Slam captions

- [`examples/hello-keyframes/`](examples/hello-keyframes/index.html) — CSS `@keyframes` + inline SVG (`1280×720 @ 30fps`)
- [`examples/motion-cards/`](examples/motion-cards/index.html) — GSAP timeline + staggered glass cards
- [`examples/audio-sfx/`](examples/audio-sfx/index.html) & [`examples/sound-design-studio/`](examples/sound-design-studio/index.html) — Multi-track `<audio>` WAV muxing & 48 kHz procedural SFX + DSP chain
- [`examples/svg-filters-goo/`](examples/svg-filters-goo/index.html) — Native SVG `<filter>` DAGs (liquid metaball goo, RGB split, neon bloom)
- [`examples/webgl2-3d-showcase/`](examples/webgl2-3d-showcase/index.html) — Headless WebGL2 GLSL ES 3.00 shader + CSS 3D `preserve-3d` orbiting ring
- [`examples/lower-thirds-alpha/`](examples/lower-thirds-alpha/index.html) — Parametric transparent `--alpha` ProRes 4444 / WebM VP9 broadcast nameplate
- Plus 11 more skill demos (`animation-principles`, `shot-cards-reel`, `explainer-hype`, `product-launch`, `art-motion-editorial`, `kinetic-typography`, `data-charts`, `logo-motion`, `talking-head-broll`, `creative-coding-canvas`, `remotion-compat`) — see [`examples/README.md`](examples/README.md).

## Benchmark (8.0s · 600 Frames · `1920×1080 @ 75fps` · Apple M3 8 GB)

Heavy stress scene: 4× `filter: blur(72px)` screen-blended orbs, 12× `backdrop-filter: blur(22px)` frosted-glass cards, 14× `92px` shadows, 280-point 3D Fibonacci sphere + 560 edges, 8 gyroscopic rings, 5 harmonic ribbons, 32 EQ bars. Full benchmark scripts & reports: [`bench/run_h2h.sh`](bench/run_h2h.sh), [`bench/head-to-head-report.md`](bench/head-to-head-report.md), [`bench/ultra-blur-8s-600f-report.md`](bench/ultra-blur-8s-600f-report.md).

| Engine | Mode | Wall Time | FPS | Peak RSS | MP4 Size | SSIM vs HF |
|---|---|---:|---:|---:|---:|---:|
| **ArcaMotion** | CPU (`libx264`) | **54.08 s** | **11.1** | **159.9 MB** | **5.8 MB** | 0.8145 |
| **ArcaMotion** | HW (`--hw` VT) | **36.08 s** | **16.6** | **85.0 MB** | **8.3 MB** | 0.8136 |
| **HyperFrames `0.10.79`** | CPU (`--no-browser-gpu`) | 267.66 s | 2.2 | 337.8 MB | 11 MB | 0.9768 |
| **HyperFrames `0.10.79`** | HW (`--gpu --browser-gpu`) | 94.38 s | 6.4 | 188.6 MB | 24 MB | 0.9784 |
| **BloodMotion `0.4.0`** | CPU (`libx264`) | 115.49 s | 5.2 | 634.6 MB | 12 MB | **0.9480** |
| **`fframes 1.5.0`** | CPU (`libx264`, no backdrop blur) | 118.94 s | 5.0 | 620.7 MB | 7.4 MB | 0.6835 |
| **`fframes 1.5.0`** | HW (`VT`, no backdrop blur) | 111.02 s | 5.4 | 1,341.5 MB | 16 MB | 0.6822 |

## Highlights

- **Cross-Platform Native Engine:** Runs on macOS Apple Silicon (NEON + CoreText + JavaScriptCore) and Linux `x86_64`/`arm64` (Portable C/NEON + `stb_truetype`/`stb_image` + embedded QuickJS-NG).
- **Real CSS Blur & Glassmorphism:** Downsampled 3-pass Kovesi Gaussian approximation with 99.7% energy conservation (`filter: blur(R)` + `mix-blend-mode: screen`) and inverse-Jacobian SDF `backdrop-filter: blur(R)`.
- **Native `<audio>` Track Muxing:** Embed `<audio src="sfx.wav" data-start="0" data-volume="1.0">` directly in HTML; `arcamotion render` automatically mixes and muxes 48 kHz stereo AAC into the output MP4.
- **CPU (`libx264`), Hardware (`--hw` VideoToolbox), & Offline (`--native`):** Portable `libx264` default, Apple VideoToolbox HW acceleration, or zero-FFmpeg pure-Arca H.264 Baseline draft mode.
