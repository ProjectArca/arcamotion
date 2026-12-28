# Head-to-Head Benchmark & `launch-film` Compatibility Report (CR-22)

Reproducible head-to-head benchmark script: [`bench/run_h2h.sh`](./run_h2h.sh).

## 1. Identical-Composition Benchmark (`examples/motion-cards/index.html`)

- **Composition:** [`examples/motion-cards/index.html`](../examples/motion-cards/index.html) — `1920×1080 @ 60fps`, `10.0 s` (`600 frames`), GSAP 3 timeline + CSS Grid HUD + live DOM counter updates + Canvas 2D bokeh particles & sine wave.
- **Machine:** Apple M3 (8 cores, 8 GB unified memory), macOS `arm64`.
- **Methodology:** 3 consecutive cold rounds (`--no-cache`, `-q standard`, `libx264`), reporting median wall time, effective FPS, cold CLI startup (`--version`, 5× median), peak RSS (`/usr/bin/time -l`), MP4 size, and FFmpeg SSIM/PSNR on identical 600-frame outputs.

| Engine | Cold Startup | 3× Cold Wall Times | **Median Wall Time** | **Effective FPS** | **Peak RSS** | **MP4 Size** | **Visual Parity (SSIM)** |
|---|---:|---|---:|---:|---:|---:|---|
| **ArcaMotion `0.3.0+`** | **5.4 ms** | `3.497 s`, `3.181 s`, `4.269 s` | **3.497 s** | **171.6 fps** | **230.5 MB** | **1,029.5 KB** | `0.9329` vs BloodMotion (Y: `0.9087`, U/V: `0.9815`) |
| **BloodMotion `0.4.0`** | 32.3 ms | `3.665 s`, `3.527 s`, `3.404 s` | 3.527 s | 170.1 fps | 269.9 MB | 1,522.9 KB | reference peer (native engine) |
| **HyperFrames `0.10.76`** *(prior same-machine run, [`bench/report.md`](./report.md))* | Node + Chromium | `42.414 s` (R1) | 42.41 s | 14.1 fps | 346.2 MB | 1,331 KB | Chromium browser reference |

### Reproduce Yourself (macOS or Linux)
```sh
./bench/run_h2h.sh examples/motion-cards/index.html
# With HyperFrames installed:
HYPERFRAMES_BIN=$(which hyperframes) ./bench/run_h2h.sh examples/motion-cards/index.html
```

> **Honest Scope Note:** ArcaMotion is ~12× faster than Chromium-based HyperFrames on `motion-cards` (`171.6 fps` vs `14.1 fps`) and ~5× faster on the heavy blur stress test ([`ultra-blur-8s-600f-report.md`](./ultra-blur-8s-600f-report.md), where SSIM vs HyperFrames is `0.8145`). Speed gains apply to compositions within ArcaMotion's documented HTML/CSS/SVG/Canvas/WebGL2 subset ([`docs/reference.md`](../docs/reference.md)); full arbitrary web pages still get highest browser-exact fidelity from Chromium.

---

## 2. `bloodmotion/examples/launch-film` Compatibility Audit (`v0.3.0+`)

Evaluated directly against the unmodified 60-second (`3,600 frames`, `1920×1080 @ 60fps`) third-party HyperFrames-family composition `bloodmotion/examples/launch-film/index.html` using `arcamotion check` and 10 full-resolution `1920×1080` visual snapshots (`t = 2, 14.6, 18, 19.6, 21.3, 23.2, 27, 34, 45, 55 s`) on Apple M3 (`macOS CGL OpenGL 4.1 Core`):

| Effect / Subsystem | Status (`v0.3.0+`) | Observed Evidence |
|---|---|---|
| **JS Runtime & DOM (`<template>`, `children`, entities)** | **PASS** | `0` `JS_ERROR`s on `arcamotion check` (was 5 fatal errors / 150 duplicate log lines in `v0.2.0`) |
| **HTML/CSS Layout, Sprite Atlas & Split Wipe** | **PASS** | Pixel-by-pixel Chrome vs Engine comparison (`t=34s`) & 300-frame atlas (`t=45s`) render crisply |
| **CSS 3D (`preserve-3d` depth-sorted card ring)** | **PASS** | Orbiting 3D UI cards around `"CSS 3D"` (`t=14.6s`) depth-sort and perspective-warp cleanly |
| **SVG `<filter>` DAG (Liquid Metaball `"Filters"`)** | **PASS** | Molten orange gooey `"Filters"` (`t=19.6s`) renders full `feGaussianBlur` + `feColorMatrix` alpha threshold |
| **Canvas 2D Particles (`"Canvas"`)** | **PASS** | Thousands of multi-color particle dots forming `"Canvas"` (`t=21.3s`) render cleanly |
| **WebGL2 Chromatic Liquid Glass (`#glass`)** | **PASS (macOS)** | Chromatic RGB-dispersed liquid glass orb refracting `"WebGL"` (`t=23.2s`) renders natively |
| **WebGL2 3,600-Tile Instanced Wall (`#wall`)** | **PASS (macOS)** | Full 3,600-tile instanced perspective wall (`t=55s`, `3.7 MB` PNG) renders natively |
| **Unsupported CSS Properties (15 minor rules)** | **WARN (honest)** | `arcamotion check` explicitly reports `vertical-align`, `::after content`, `word-spacing`, `border-bottom-*-radius`, `font-style` instead of failing silently |

- **Linux WebGL2 Note (CR-20):** On Linux machines without Mesa EGL/GLES libraries, `#glass` and `#wall` will emit `[warn] WEBGL2_UNAVAILABLE` until `libegl1 libgles2 libgl1-mesa-dri` (Debian/Ubuntu) or `mesa-libEGL mesa-libGLES` (Fedora) are installed. Linux CI (`ubuntu-latest`) installs those packages and verifies `examples/webgl2-3d-showcase/index.html` automatically.
