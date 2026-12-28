# ArcaMotion

Native, headless HTML5 / CSS3 / SVG / Canvas 2D / GSAP / HyperFrames motion-graphics video renderer written in **Arca `0.2.0`** — with real `filter: blur()`, `backdrop-filter: blur()`, CSS outer `box-shadow` cutouts, native `<audio>` multi-track muxing, and zero Chromium/browser runtime overhead.

![ArcaMotion vs BloodMotion vs HyperFrames Benchmark](bench/benchmark-overview.png)

## Requirements

- **Operating System / Architecture:** **macOS Apple Silicon (`darwin/arm64`)** currently required.
  - Rasterization & text use ARM64 NEON, CoreText, and ImageIO (`pkg/raster`), and JS/GSAP uses `JavaScriptCore.framework` (`pkg/jsc`).
  - **Linux / Windows status:** Not yet supported for production rendering (the `pkg/raster` and `pkg/jsc` Linux targets currently compile stubs only). A portable scalar/SSE raster + FreeType + QuickJS backend is planned on the roadmap.
- **Compiler (build from source):** **Arca `0.2.0`** (`arca --version` → `0.2.0`). Download from [ProjectArca/arca releases](https://github.com/ProjectArca/arca/releases/tag/v0.2.0), or grab a prebuilt macOS binary directly from [ArcaMotion releases](https://github.com/ProjectArca/arcamotion/releases).
- **Runtime (`ffmpeg`):** `ffmpeg` on `PATH` (e.g. `brew install ffmpeg`) is required for default `libx264`, `--hw` (VideoToolbox), `h265`, `webm`, `mov`, `gif`, and `<audio>` track muxing.
  - **Without `ffmpeg`:** pass `--native` to use the built-in pure-Arca H.264 Baseline draft encoder (zero external tools, video-only, intended for fast offline drafts rather than final delivery quality).

## Quick Start

All first-party native adapters (`pkg/raster` and `pkg/jsc`) are vendored inside this repository so a clean clone builds out of the box on macOS Apple Silicon:

```sh
# 1. Build from a clean clone (requires Arca 0.2.0)
arca build --backend=c -O3 -o build/arcamotion src/main.arca

# 2. Verify environment (raster, JavaScriptCore, ffmpeg)
./build/arcamotion doctor

# 3. Render an example with CSS keyframes + multi-track <audio> SFX
./build/arcamotion render examples/audio-sfx/index.html -o audio_demo.mp4

# 4. Render with Apple VideoToolbox hardware acceleration
./build/arcamotion render bench/ultra-blur-8s-600f/index.html -f 75 --hw -o out.mp4

# 5. Export still PNG snapshots before a full render
./build/arcamotion snapshot examples/audio-sfx/index.html --at 0.5,1.2,2.5 -o preview
```

### Examples

- [`examples/hello-keyframes/`](examples/hello-keyframes/index.html) — CSS `@keyframes` + inline SVG (`1280×720 @ 30fps`)
- [`examples/motion-cards/`](examples/motion-cards/index.html) — GSAP timeline + staggered glass cards
- [`examples/audio-sfx/`](examples/audio-sfx/index.html) — Multi-track `<audio src="..." data-start="..." data-volume="...">` SFX muxing (`bed.wav` + `chime.wav`)

## Benchmark (8.0s · 600 Frames · `1920×1080 @ 75fps` · Apple M3 8 GB)

Heavy stress scene ([`bench/ultra-blur-8s-600f/index.html`](bench/ultra-blur-8s-600f/index.html)): 4× `filter: blur(72px)` screen-blended orbs, 12× `backdrop-filter: blur(22px)` frosted-glass cards, 14× `92px` shadows, 280-point 3D Fibonacci sphere + 560 edges, 8 gyroscopic rings, 5 harmonic ribbons, 32 EQ bars. Full report: [`bench/ultra-blur-8s-600f-report.md`](bench/ultra-blur-8s-600f-report.md).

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

- **Real CSS Blur & Glassmorphism:** Downsampled 3-pass Kovesi Gaussian approximation with 99.7% energy conservation (`filter: blur(R)` + `mix-blend-mode: screen`) and inverse-Jacobian SDF `backdrop-filter: blur(R)`.
- **Native `<audio>` Track Muxing:** Embed `<audio src="sfx.wav" data-start="0" data-volume="1.0">` directly in HTML; `arcamotion render` automatically mixes and muxes 48 kHz stereo AAC into the output MP4.
- **CPU (`libx264`) & Hardware (`--hw` VideoToolbox):** Default `libx264` output, opt-in `--hw` / `--videotoolbox` for up to `16.6 fps` at `85 MB` peak RSS, or zero-FFmpeg `--native` H.264 Baseline draft mode.
- **270 KB Native Binary:** Pure Arca `0.2.0` + ARM64 NEON SIMD (`pkg/raster`) + macOS CoreText & JavaScriptCore (`pkg/jsc`).
