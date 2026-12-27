# ArcaMotion

Native, headless HTML5 / CSS3 / SVG / Canvas 2D / GSAP / HyperFrames motion-graphics video renderer written in **Arca** — with real `filter: blur()`, `backdrop-filter: blur()`, CSS outer `box-shadow` cutouts, native `<audio>` multi-track muxing, and zero Chromium/browser runtime overhead.

![ArcaMotion vs BloodMotion vs HyperFrames Benchmark](bench/benchmark-overview.png)

## Benchmark (8.0s · 600 Frames · `1920×1080 @ 75fps` · Apple M3 8 GB)

Heavy stress scene ([`bench/ultra-blur-8s-600f/index.html`](bench/ultra-blur-8s-600f/index.html)): 4× `filter: blur(72px)` screen-blended orbs, 12× `backdrop-filter: blur(22px)` frosted-glass cards, 14× `92px` shadows, 280-point 3D Fibonacci sphere + 560 edges, 8 gyroscopic rings, 5 harmonic ribbons, 32 EQ bars. Full report: [`bench/ultra-blur-8s-600f-report.md`](bench/ultra-blur-8s-600f-report.md).

| Engine | Mode | Wall Time | FPS | Peak RSS | MP4 Size | SSIM vs HF |
|---|---|---:|---:|---:|---:|---:|
| **ArcaMotion `v0.1.0`** | CPU (`libx264`) | **54.08 s** | **11.1** | **159.9 MB** | **5.8 MB** | 0.8145 |
| **ArcaMotion `v0.1.0`** | HW (`--hw` VT) | **36.08 s** | **16.6** | **85.0 MB** | **8.3 MB** | 0.8136 |
| **HyperFrames `0.10.79`** | CPU (`--no-browser-gpu`) | 267.66 s | 2.2 | 337.8 MB | 11 MB | 0.9768 |
| **HyperFrames `0.10.79`** | HW (`--gpu --browser-gpu`) | 94.38 s | 6.4 | 188.6 MB | 24 MB | 0.9784 |
| **BloodMotion `0.4.0`** | CPU (`libx264`) | 115.49 s | 5.2 | 634.6 MB | 12 MB | **0.9480** |
| **`fframes 1.5.0`** | CPU (`libx264`, no backdrop blur) | 118.94 s | 5.0 | 620.7 MB | 7.4 MB | 0.6835 |
| **`fframes 1.5.0`** | HW (`VT`, no backdrop blur) | 111.02 s | 5.4 | 1,341.5 MB | 16 MB | 0.6822 |

## Highlights

- **Real CSS Blur & Glassmorphism:** Downsampled 3-pass Kovesi Gaussian approximation with 99.7% energy conservation (`filter: blur(R)` + `mix-blend-mode: screen`) and inverse-Jacobian SDF `backdrop-filter: blur(R)`.
- **Native `<audio>` Track Muxing:** Embed `<audio src="sfx.wav" data-start="0" data-volume="1.0">` directly in HTML; `arcamotion render` automatically mixes and muxes 48 kHz stereo AAC into the output MP4.
- **CPU (`libx264`) & Hardware (`--hw` VideoToolbox):** Default portable `libx264` output or opt-in `--hw` / `--videotoolbox` for up to `16.6 fps` at `85 MB` peak RSS.
- **270 KB Native Binary:** Pure Arca + ARM64 NEON SIMD (`arca/pkg/raster`) + macOS CoreText & JavaScriptCore (`arca/pkg/jsc`).

## Quick Start

```sh
# Build from source (requires Arca >= 0.2.0)
arca build --backend=c -O3 -o build/arcamotion src/main.arca

# Verify environment
./build/arcamotion doctor

# Render HTML/GSAP composition (CPU libx264)
./build/arcamotion render bench/benchmark-showcase/index.html -f 60 -q high -o out.mp4

# Render with Apple VideoToolbox HW acceleration
./build/arcamotion render bench/ultra-blur-8s-600f/index.html -f 75 --hw -o out.mp4

# Export still frame snapshots
./build/arcamotion snapshot bench/benchmark-showcase/index.html --at 1.5,4.8,8.2 -o preview
```
