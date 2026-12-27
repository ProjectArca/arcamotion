# Ultra Blur & Shadow 15s Stress Benchmark (`1920×1080 @ 60fps` · 900 Frames)

Scene: [`bench/ultra-blur-15s/index.html`](./ultra-blur-15s/index.html) (HTML5/CSS3/GSAP/Canvas 2D) & [`bench/fframes-ultra-bench/src/main.rs`](./fframes-ultra-bench/src/main.rs) (Rust `fframes 1.5.0` SVG port with `feGaussianBlur` + `feDropShadow`).
Hardware: **Apple M3 (8 cores, 8 GB RAM), macOS 26.3 (`arm64`)**.

## Workload (960+ Primitives / Frame, 15.0s = 900 Frames)
- **4× huge ambient neon orbs:** `560–720px`, `radial-gradient`, `filter: blur(72px)`, `mix-blend-mode: screen`
- **14× heavy soft shadows:** `0 32px 92px rgba(0,0,0,0.68)` + glowing badge shadow (`0 18px 54px`)
- **12× overlapping frosted glassmorphism cards:** `backdrop-filter: blur(22px)`, multi-phase GSAP rotation/scale/translate, gradient progress bars, live DOM counters
- **Canvas 2D vector load:** 280-point 3D Fibonacci sphere + 560 constellation edges + 8 gyroscopic rings (16 arcs) + 6-line radar sweep + 5 harmonic ribbons + 32 equalizer bars

## Results (Cold Render, Uncontended, 900 Frames `1080p60` H.264)

| Engine | Backend / Features | Wall Time | FPS | Peak RSS | Binary Size | MP4 Size | SSIM vs HF |
|---|---|---:|---:|---:|---:|---:|---:|
| **ArcaMotion (`--hw` VT)** | NEON CPU + `VideoToolbox` HW *(no `backdrop-filter`)* | **38.98 s** | **23.1 fps** | **78.0 MB** | **270 KB** | 12 MB | 0.8826 |
| **ArcaMotion (`x264` CPU)** | NEON CPU + `libx264` *(no `backdrop-filter`)* | **46.27 s** | **19.5 fps** | 161.5 MB | **270 KB** | **9.9 MB** | 0.8828 |
| **HyperFrames `0.10.76`** | Chromium GPU compositing + `ffmpeg` *(full blur/glass)* | **143.45 s** | **6.3 fps** | 338.5 MB | ~350 MB | 19 MB | 1.0000 |
| **BloodMotion `0.4.0`** | Native + `libx264` *(full blur/glass)* | **167.14 s** | **5.4 fps** | 463.9 MB | 8.0 MB | 19 MB | **0.9787** |
| **`fframes 1.5.0`** | `tiny-skia` CPU + `feDropShadow`/`feGaussianBlur` + VT HW | **175.65 s** | **5.1 fps** | 1,286.7 MB | 20 MB | 28 MB | 0.8033 |

## Honest Feature Parity & Takeaways
- **When full frosted `backdrop-filter: blur(22px)` is required:**
  - **HyperFrames Chromium (GPU)** actually beats CPU-bound `BloodMotion 0.4.0` (`143.5 s` vs `167.1 s`) and `fframes tiny-skia` (`175.6 s`) because Apple M3 GPU accelerates full-screen Gaussian blur passes.
  - **BloodMotion `0.4.0`** delivers near-exact Chromium parity (**`SSIM 0.9787` / `30.66 dB`**) including real frosted glass blur, at `167.1 s` and `463.9 MB` RSS.
- **ArcaMotion (`39.0 s` / `78.0 MB` RSS):** **3.68× faster than Chromium**, **4.29× faster than BloodMotion**, **4.51× faster than `fframes`**, using **4.3×–16.5× less RAM** on a **270 KB** binary — **caveat:** ArcaMotion currently skips CSS `backdrop-filter: blur(22px)` and full-element `filter: blur(72px)` (rendering sharp translucent cards over radial glows + analytical SDF shadows instead, hence `SSIM 0.8826`).
- **`fframes 1.5.0` (`tiny-skia` CPU):** Heavy per-frame SVG `feGaussianBlur` + `14× feDropShadow` offscreen buffers push Peak RSS to **`1.29 GB`** (`175.6 s`). *(Skia Metal GPU backend would dramatically change `fframes` numbers on Apple Silicon, whereas here we benchmarked the built-in `tiny-skia` CPU renderer.)*

## Visual Artifacts (`t = 7.5s`, Frame 450/900)
- `bench/out/ultra15/am_hw_f450.png` (ArcaMotion `--hw`)
- `bench/out/ultra15/bm040_f450.png` (BloodMotion `v0.4.0`)
- `bench/out/ultra15/ff_f450.png` (`fframes 1.5.0`)
- `bench/out/ultra15/hf_f450.png` (HyperFrames Chromium)
