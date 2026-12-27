# Ultra Blur & Shadow 8s Benchmark — CPU & HW (`1920×1080 @ 75fps` · 600 Frames)

Scene: [`bench/ultra-blur-8s-600f/index.html`](./ultra-blur-8s-600f/index.html) (HTML5/CSS3/GSAP/Canvas 2D) & [`bench/fframes-ultra-bench/src/main.rs`](./fframes-ultra-bench/src/main.rs) (`fframes 1.5.0` `CpuFrameRenderer`).
Hardware: **Apple M3 (8 cores, 8 GB RAM), macOS 26.3 (`arm64`)**.

All MP4 outputs verified with `ffprobe`: **`h264,1920,1080,75/1,600`** (`--no-cache`, sequential, uncontended).

## Complete Matrix (CPU & HW Side-by-Side)

| Engine | Mode | Wall Time | FPS | Peak RSS | MP4 Size | SSIM vs HF | Notes |
|---|---|---:|---:|---:|---:|---:|---|
| **ArcaMotion** | CPU (`libx264`) | **54.08 s** | **11.1** | **159.9 MB** | **5.8 MB** | 0.8145 | Real `blur(72px)` + `backdrop-filter: blur(22px)` + `box-shadow` cutout |
| **ArcaMotion** | HW (`--hw` VT) | **36.08 s** | **16.6** | **85.0 MB** | **8.3 MB** | 0.8136 | NEON CPU render + `h264_videotoolbox` |
| **HyperFrames `0.10.79`** | CPU (`--no-browser-gpu`) | **267.66 s** | **2.2** | 337.8 MB | 11 MB | 0.9768 | Chromium SwiftShader software + `libx264` |
| **HyperFrames `0.10.79`** | HW (`--gpu --browser-gpu`) | **94.38 s** | **6.4** | 188.6 MB | 24 MB | 0.9784 | Chromium Metal GPU + VideoToolbox HW encoder |
| **HyperFrames `0.10.79`** | Auto (GPU + `libx264`) | **103.31 s** | **5.8** | 340.6 MB | 12 MB | 1.0000 | Default reference (Metal GPU blur + `libx264`) |
| **BloodMotion `0.4.0`** | CPU (`libx264`) | **115.49 s** | **5.2** | 634.6 MB | 12 MB | **0.9480** | Real blur/glass + near-exact Chromium parity |
| **BloodMotion `0.4.0`** | HW | N/A | N/A | N/A | N/A | N/A | `v0.4.0` binary only ships `libx264` (no `videotoolbox` encoder flag) |
| **`fframes 1.5.0`** | CPU (`libx264`) | **118.94 s** | **5.0** | 620.7 MB | 7.4 MB | 0.6835 | `tiny-skia` CPU + `ffmpeg libx264` (**no** CSS `backdrop-filter`) |
| **`fframes 1.5.0`** | HW (VT) | **111.02 s** | **5.4** | 1,341.5 MB | 16 MB | 0.6822 | `tiny-skia` CPU + `h264_videotoolbox` (**no** CSS `backdrop-filter`) |

## Key Speedups (8s · 600 Frames · `1080p75`)
- **CPU (`libx264`)**: `ArcaMotion` (**54.08 s**) is **2.14× faster** than `BloodMotion` (`115.49 s`), **2.20× faster** than `fframes` (`118.94 s`), and **4.95× faster** than `HyperFrames --no-browser-gpu` (`267.66 s`).
- **HW (VideoToolbox)**: `ArcaMotion` (**36.08 s**) is **2.62× faster** than `HyperFrames --gpu` (`94.38 s`) and **3.08× faster** than `fframes VT` (`111.02 s`), with **2.22×–15.78× lower Peak RSS** (`85.0 MB` vs `188.6 MB` / `1,341.5 MB`).
- **Visual Parity (`frame 300`, `t = 4.0s`)**: `bench/out/u8_600/{am_x264,am_hw,hf_hw,hf_cpu,hf,bm040,ff_x264,ff}_f300.png`.
