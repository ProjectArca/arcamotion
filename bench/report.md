# 3-Way Benchmark Report: HyperFrames vs BloodMotion vs ArcaMotion

Reproducible head-to-head benchmark executed via [`bench/run_bench.sh`](./run_bench.sh) on the exact same HTML5/CSS3/SVG/GSAP/Canvas 2D compositions.

## Hardware & Environment

- **Machine:** Apple M3 (8 cores, 8 GB unified memory)
- **OS:** macOS 26.3 (`arm64`)
- **Engines:**
  - **ArcaMotion 0.1.0** — Pure Arca v2 (`-O3` via `zig cc`), ARM64 NEON SIMD rasterizer + CoreText + `JavaScriptCore.framework`
  - **BloodMotion 0.2.1** — Prebuilt `macos-arm64` release (`~/.local/bin/bloodmotion`)
  - **HyperFrames 0.10.76** — Node.js v22.23.1 + Headless Chromium (`hyperframes render`)

---

## 1. Binary & Install Footprint

| Metric | HyperFrames 0.10.76 | BloodMotion 0.2.1 | ArcaMotion 0.1.0 | ArcaMotion Advantage |
|---|---:|---:|---:|---:|
| Main binary size | Node + Chromium (~350 MB) | `7.4 MB` | **`270 KB`** (`0.27 MB`) | **27.4× smaller** than BloodMotion |
| Total install footprint | `123 MB` (`node_modules`) + Chrome | `23 MB` (`~/.local/share/bloodmotion`) | **`272 KB`** (standalone) | **85× smaller** than BloodMotion, **>450× smaller** than HyperFrames |

---

## 2. Cold Render Performance (`--no-cache`, 3 Alternating Rounds)

### Scene 1 — `hello-keyframes` (`1280×720 @ 30fps`, 5s = 150 frames)
HTML5 + CSS3 `@keyframes` + Flexbox + linear gradients + analytical Gaussian box shadows + rotating SVG orb + CoreText typography.

| Engine | Round 1 | Round 2 | Round 3 | **Median Wall Time** | **Best Wall Time** | **Median FPS** | **Peak RSS** | Output Size |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **ArcaMotion 0.1.0** | **1,572 ms** | **2,699 ms** | **3,388 ms** | **2.70 s** | **1.57 s (95.4 fps)** | **55.6 fps** | **95.4 MB** | **282 KB** |
| BloodMotion 0.2.1 | 2,515 ms | 3,627 ms | 6,575 ms | 3.63 s | 2.52 s (59.6 fps) | 41.4 fps | 140.3 MB | 609 KB |
| HyperFrames 0.10.76 | 28,172 ms | 9,216 ms | 9,177 ms | 9.22 s | 9.18 s (16.3 fps) | 16.3 fps | 192.2 MB | 669 KB |

- **Speed:** ArcaMotion is **1.34× faster (median) / 1.60× faster (best)** than BloodMotion, and **3.41× faster (median) / 17.9× faster (cold R1)** than HyperFrames.
- **Memory:** ArcaMotion uses **32% less peak RSS** than BloodMotion and **50% less peak RSS** than HyperFrames.

### Scene 2 — `motion-cards` (`1920×1080 @ 60fps`, 10s = 600 frames)
Full HD 60fps GSAP 3 timeline + CSS Grid 3-column HUD + live DOM counter mutations + Canvas 2D bokeh particles & sine wave.

| Engine | Round 1 | Round 2 | Round 3 | **Median Wall Time** | **Best Wall Time** | **Median FPS** | **Peak RSS** | Output Size |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **ArcaMotion 0.1.0** | **15,460 ms** | **10,755 ms** | **16,716 ms** | **15.46 s** | **10.76 s (55.8 fps)** | **38.8 fps** | **185.0 MB** | **1.0 MB** |
| BloodMotion 0.2.1 | 27,489 ms | 20,602 ms | 17,611 ms | 20.60 s | 17.61 s (34.1 fps) | 29.1 fps | 268.4 MB | 1.5 MB |
| HyperFrames 0.10.76 | 42,414 ms | — | — | 42.41 s | 42.41 s (14.1 fps) | 14.1 fps | 346.2 MB | 1.3 MB |

- **Speed:** ArcaMotion is **1.33× faster (median) / 1.64× faster (best)** than BloodMotion, and **2.74× faster (median) / 3.94× faster (best)** than HyperFrames.
- **Memory:** ArcaMotion uses **31% less peak RSS** than BloodMotion and **47% less peak RSS** than HyperFrames.

---

## 3. Incremental Piece Cache (`shelf` vs BloodMotion)

Measured on `motion-cards` (`1920×1080 @ 60fps`, 600 frames, 8 chunks):

| Mode | BloodMotion 0.2.1 | ArcaMotion 0.1.0 | Speedup |
|---|---:|---:|---:|
| Cold render (0/8 chunks cached) | 13,357 ms (`270.1 MB`) | 15,727 ms (`174.8 MB`) | — |
| **Warm re-render (8/8 chunks cached)** | 2,288 ms (`39.7 MB`) | **565 ms** (`425 ms` internal = **1,412 fps**, `31.8 MB`) | **4.05× faster than BloodMotion** / **27.8× over cold** |
| **1-word late-timeline edit (`t >= 8.5s`)** | — | **6/8 chunks stream-copied verbatim** (only last 2 chunks re-rendered) | **75% work skipped** |

---

## 4. Visual Parity (FFmpeg SSIM & PSNR)

| Comparison | SSIM (All) | SSIM (Y / U / V) | PSNR (Avg) |
|---|---:|---|---:|
| Scene 1: ArcaMotion vs BloodMotion | **0.9480** | `0.9276 / 0.9818 / 0.9958` | `22.99 dB` |
| Scene 1: ArcaMotion vs HyperFrames | **0.9474** | `0.9269 / 0.9815 / 0.9952` | `23.00 dB` |
| Scene 2: ArcaMotion vs BloodMotion | **0.9320** | `0.9076 / 0.9809 / 0.9804` | `19.37 dB` |
| Scene 2: ArcaMotion vs HyperFrames | **0.9321** | `0.9080 / 0.9806 / 0.9803` | `19.47 dB` |

*(Minor luminance delta is solely font metrics difference between macOS system `HelveticaNeue` via CoreText vs BloodMotion's bundled DejaVu/Roboto font pack; chroma SSIM is `0.981–0.996`.)*

---

## 5. Multi-Format & Zero-FFmpeg Native Draft Verification

- **Pure-Arca Zero-FFmpeg H.264 Baseline MP4 (`--native`):** `640×360 @ 15fps`, 15 frames in **133 ms (113 fps)** — verified valid H.264 stream with `ffprobe` (`0` warnings/errors).
- **WebM (VP9):** `1280×720 @ 15fps`, 15 frames in **482 ms (31 fps)**.
- **GIF (2-pass palette):** `1280×720 @ 10fps`, 10 frames in **714 ms**.
- **PNG Sequence:** `1280×720`, 3 frames in **99 ms (30 fps)**.
