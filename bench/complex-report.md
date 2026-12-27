# 4-Way Complex Motion Stress Benchmark (`1920×1080 @ 60fps`, 480 Frames)

Scene: [`bench/complex-motion/index.html`](./complex-motion/index.html) (HTML5/CSS3/GSAP/Canvas 2D) & [`bench/fframes-bench/src/main.rs`](./fframes-bench/src/main.rs) (Rust `fframes` SVG port).
Hardware: **Apple M3 (8 cores, 8 GB RAM), macOS 26.3 (`arm64`)**.

## Workload (250+ Animated Primitives / Frame)
- **Layer 1:** 6 counter-rotating orbital telemetry rings (12 arcs, dynamic sweep & radius)
- **Layer 2:** 3D rotating Fibonacci sphere (**180 particles** + perspective projection + O(N) constellation edges)
- **Layer 3:** 3 layered phase-coupled harmonic wave ribbons (80 segments each)
- **Layer 4:** 24 spring-damped equalizer bars
- **Layer 5:** 6 staggered floating KPI cards (shadows, progress bars, rotation, live DOM counter updates, GSAP timeline)
- **Layer 6:** Bottom HUD ticker & animated progress bar

## Final Results (Cold Render, Uncontended, 480 Frames `1080p60` H.264)

| Engine | Input | Raster / Encode | Wall Time | Effective FPS | Peak RSS | Binary Size | Output MP4 | SSIM vs HF |
|---|---|---|---:|---:|---:|---:|---:|---:|
| **ArcaMotion (opt, `--hw`)** | HTML/CSS/GSAP/Canvas | Arca v2 NEON + `VideoToolbox` HW | **16.48 s** | **29.1 fps** | **94.2 MB** | **270 KB** | 6.2 MB | 0.9157 |
| **ArcaMotion (opt, CPU)** | HTML/CSS/GSAP/Canvas | Arca v2 NEON + `libx264` | **30.96 s** | **15.5 fps** | 150.4 MB | **270 KB** | **5.0 MB** | 0.9152 |
| **fframes 1.5.0** | Rust SVG (`Svgr`) | `tiny-skia` CPU + `VideoToolbox` HW | 56.89 s *(best: 39.4 s)* | 8.4 fps *(12.2 fps)* | 197.1 MB | 20 MB | 14 MB | 0.8653 |
| **BloodMotion 0.4.0** | HTML/CSS/GSAP/Canvas | Native + `libx264` | 61.58 s | 7.8 fps | 156.9 MB | 8.0 MB | 8.6 MB | **0.9870** |
| **HyperFrames 0.10.76** | HTML/CSS/GSAP/Canvas | Headless Chromium + `ffmpeg` | 138.91 s | 3.5 fps | 321.3 MB | ~350 MB | 8.7 MB | 1.0000 |

### ArcaMotion Before → After Optimization Summary
| Mode | Before (`v0.1.0` baseline) | After (optimized) | Speedup | Peak RSS | SSIM vs HF |
|---|---:|---:|---:|---:|---:|
| CPU (`libx264`) | 90.01 s (`5.3 fps`) | **30.96 s (`15.5 fps`)** | **2.91× faster** | 144.8 → 150.4 MB | 0.9074 → **0.9152** |
| HW (`--hw` VideoToolbox) | — | **16.48 s (`29.1 fps`)** | **5.46× vs baseline** | **94.2 MB** | **0.9157** |

## What Made ArcaMotion 2.91×–5.46× Faster
1. **`arca/pkg/raster/csrc/arca_raster.c`:**
   - **Full ARM64 NEON `U`/`V` plane** in `arca_raster_rgba_to_yuv420` (eliminated 249M scalar loop iterations/render).
   - **Zero-locale inline `fast_f64` / `fast_int` / `parse_hex_rgba_adv`** in `arca_raster_exec_canvas_cmds` (eliminated ~430K libc `sscanf`/`strtod` calls) + direct `;` command delimiter support + 2-point line fast path.
   - **Fast AA line rasterizer (`arca_raster_draw_line`):** `inv_len2`, squared-distance early reject, `sqrt()` instead of `hypot()`, and removed `g_pts` clobber on degenerate segments.
   - **Inverse-Jacobian SDF rotated `fill_gradient_linear` & `stroke_rrect`:** fixed swollen gradient bars & diagonal border artifact while cutting rotated card border cost dramatically.
   - **Faster `box_shadow`:** `sqrt` in `sdf_rrect` + `step = 4` for `blur >= 24px` with span fills.
2. **`arcamotion/src/js/`:**
   - Memoized `_normColor()` dictionary cache + state deduplication + compact rounded coords in `prelude.arca`.
   - Single-pass forward cursor in `bridge.arca` (eliminated quadratic `split()` re-scanning & full `replace(";;", "\n")` copy).
3. **`arcamotion/src/app/{args,codec}.arca`:**
   - Added opt-in **`--hw` / `--videotoolbox`** (`h264_videotoolbox`) while keeping deterministic `libx264` as the default.

## Notes
- **BloodMotion upgraded** from `v0.2.1` (`71.9 s`) to **`v0.4.0`** (`61.6 s`, **1.17× faster**), preserving `0.2.1` under `~/.local/share/bloodmotion/0.2.1/`.
- **`fframes 1.5.0`** & `1.5.1-rc.9` used unstable nightly `Option::map_or_default` (`E0658`) on Rust `1.97.1`; patched locally in `bench/fframes-bench/vendor/`.
- **Visual frame artifacts (`t = 4.0s`):** `bench/out/complex4/am_hw_f240.png` (ArcaMotion final), `bench/out/complex3/bm040_f240.png` (BloodMotion `v0.4.0`), `bench/out/complex2/ff_f240.png` (`fframes 1.5.0`), `bench/out/complex2/hf_f240.png` (Chromium).
