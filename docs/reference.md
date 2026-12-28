# ArcaMotion Reference — Supported CSS, CLI Flags, Cache & Performance

## 1. Supported CSS Subset

ArcaMotion implements a fast native CSS3 cascade (`tag`, `.class`, `#id`, compound selectors, descendant `A B`, direct child `A > B`, CSS custom properties `--var` / `var(--var, fallback)`, `@font-face`, and `@keyframes`).

Run `arcamotion check index.html` before rendering to catch any unsupported CSS property (`[warn] UNSUPPORTED_CSS`).

### Layout & Box Model
| Property | Supported Values |
|---|---|
| `box-sizing` | `border-box` (default behavior) |
| `display` | `block`, `flex`, `inline-flex`, `grid`, `inline`, `inline-block`, `none` |
| `position` | `static`, `relative`, `absolute`, `fixed` |
| `left`, `top`, `right`, `bottom`, `inset` | `px`, `%`, `vw`, `vh`, `em`, `rem` |
| `width`, `height` | `px`, `%`, `vw`, `vh`, `em`, `rem`, `auto` |
| `padding`, `padding-{top,right,bottom,left}` | 1–4 length values |
| `margin`, `margin-{top,right,bottom,left}` | 1–4 length values |
| `flex-direction` | `row`, `column` |
| `justify-content` | `flex-start`, `center`, `flex-end`, `space-between`, `space-around`, `space-evenly` |
| `align-items` | `stretch`, `flex-start`, `center`, `flex-end` |
| `gap`, `row-gap`, `column-gap` | length |
| `flex`, `flex-grow` | numeric grow factor |
| `grid-template-columns` | `repeat(N, ...)` or space-separated column tracks |
| `overflow`, `overflow-x`, `overflow-y` | `hidden`, `clip`, `visible` |
| `z-index` | integer (3-pass stacking: `< 0`, `0`, `> 0`) |
| `visibility` | `visible`, `hidden` |

### Visuals, Effects & Typography
| Property | Supported Values |
|---|---|
| `background`, `background-color`, `background-image`, `background-size`, `background-position` | `#rgb`, `#rrggbb`, `#rrggbbaa`, `rgb()`, `rgba()`, `hsl()`, named colors, `linear-gradient(...)`, `radial-gradient(...)`, `url(...)` sprites |
| `object-fit` | `cover`, `contain`, `fill` (on `<img>` & `<video>`) |
| `color` | any CSS color (inherited) |
| `border`, `border-{top,right,bottom,left}`, `border-width`, `border-color` | uniform and per-side directional borders / CSS triangles |
| `border-radius` | `px` or `%` |
| `box-shadow` | `ox oy blur [spread] color` (CSS outer border-box cutout) |
| `opacity` | `0.0` – `1.0` (composite group hiding all descendants including `position: absolute` children) |
| `mix-blend-mode` | `normal`, `multiply`, `screen`, `overlay`, `darken`, `lighten`, `plus-lighter`, `difference` |
| `clip-path` | `inset(...)` (px or %) |
| `filter` | `blur(Rpx)`, `url(#svg-filter)`, `brightness()`, `contrast()`, `saturate()`, `grayscale()`, `invert()` |
| `backdrop-filter`, `-webkit-backdrop-filter` | `blur(Rpx)` (frosted glass clipped to rounded rect SDF) |
| `transform`, `transform-origin`, `perspective`, `transform-style`, `backface-visibility` | 2D + projective CSS 3D (`translate3d`, `rotateX/Y/Z`, `scale`, `preserve-3d` depth sort, `backface-visibility: hidden`) |
| `font`, `font-family`, `font-size`, `font-weight`, `line-height`, `letter-spacing` | `@font-face`, `sans-serif`, `serif`, `monospace`, weights `100–900` (inherited) |
| `text-align`, `text-transform`, `white-space` | `left/center/right`, `uppercase/lowercase`, `normal/nowrap/pre/pre-wrap/pre-line` |
| `animation`, `animation-{name,duration,delay,timing-function}` | `@keyframes` + WAAPI `el.animate()` |

### Supported SVG Elements & Filters (`arcamotion check` warns `UNSUPPORTED_SVG` on others)
- **Primitives & Containers:** `<svg>`, `<g>`, `<defs>`, `<clipPath>`, `<linearGradient>`, `<radialGradient>`, `<stop>`, `<rect>`, `<circle>`, `<ellipse>` (exact 4-cubic-Bézier fill & uniform stroke), `<line>`, `<path>`, `<polygon>`, `<polyline>`, `<text>`, `<tspan>`.
- **Native SVG `<filter>` DAG:** `<filter>`, `<feGaussianBlur>`, `<feColorMatrix>`, `<feOffset>`, `<feComposite>`, `<feMerge>`, `<feMergeNode>`, `<feTurbulence>`, `<feDisplacementMap>`, `<feDropShadow>`, `<feMorphology>`, `<feFlood>`, `<feBlend>`.

### Supported Media, DOM & WebGL2
- **Media:** `<img>` (PNG/JPG/WebP), `<video>` (frame-accurate FFmpeg RGBA sync), `<audio>` (multi-track WAV/MP3 + 12 built-in `sfx:<preset>` voices + `data-fx` DSP chain), `<track>` (`.srt`/`.vtt` captions), standalone `.svg` & Lottie v5 `.json`.
- **DOM & `<template>`:** `<template>` (both HTML `<template>` and `document.createElement('template')`, `display: none` by default) with live `tpl.content.firstElementChild` whose `.style` stays active before and after `appendChild` without re-querying.
- **Headless WebGL2 (`GLSL ES 3.00`):** macOS built-in CGL OpenGL Core; Linux via `dlopen` surfaceless EGL/GLESv3 (requires optional `libegl1 libgles2 libgl1-mesa-dri` on Debian/Ubuntu, `mesa-libEGL mesa-libGLES` on Fedora/RHEL, `mesa` on Arch). If WebGL2 is requested without those libraries, `arcamotion check` and `render` emit `[warn] WEBGL2_UNAVAILABLE`.

### Currently Unsupported (reported as warnings by `arcamotion check`)
- `aspect-ratio`, `grid-template-areas`, `flex-wrap`, `mask-image`, `background-clip: text`, `calc()`, media queries (`@media`), SVG `<use>` / `<foreignObject>`, and color emoji / CJK fallback fonts (unless loaded via `@font-face`).

---

## 2. CLI Reference

### `arcamotion render <folder or page.html> [options]`
| Flag | Default | Description |
|---|---|---|
| `-o, --output <path>` | `out.mp4` | Destination output file (`.mp4`, `.webm`, `.mov`, `.gif`, or directory for `png-sequence`) |
| `-f, --fps <N>` | `data-fps` or `30` | Frame rate override |
| `-q, --quality <tier>` | `standard` | `draft` (CRF 28, ultrafast), `looks` (CRF 24, superfast), `standard` (CRF 20, veryfast), `high` (CRF 16, medium), `delivery` (CRF 14, slow) |
| `--format <fmt>` | inferred from `-o` | `mp4`, `webm`, `mov`, `gif`, `png-sequence` |
| `--codec <name>` | `h264` | `h264` (`libx264`), `h265` (`libx265`), `vp9`, `prores`, `h264_videotoolbox` |
| `--hw, --videotoolbox` | off | Apple VideoToolbox hardware H.264 encoder (macOS only) |
| `--native` | off | Built-in zero-FFmpeg pure-Arca H.264 Baseline draft encoder (video-only, lower compression quality) |
| `--crf <N>` | from `-q` | Explicit CRF override |
| `--resolution <WxH\|4k>` | `data-width`×`data-height` | Override output size (`1920x1080`, `1080p`, `720p`, `4k`) |
| `--start <S>` / `--end <S>` | `0` / `data-duration` | Render only a time slice `[start, end)` |
| `-w, --workers <N>` | CPU core count | Parallel chunk worker processes (1–16) |
| `--no-cache` | off | Bypass `.arcamotion-cache` and force a full re-render |
| `--variables <JSON>` | none | Inject JSON payload into `window.__variables` (and `HF_VARIABLES`) for parametric renders |
| `--variables-file <path>` | none | Load JSON variables from a file into `window.__variables` |
| `--alpha` | off | Transparent RGBA export (`--format mov --codec prores` ProRes 4444 or `--format webm --codec vp9`) |
| `--batch <jobs.jsonl>` | none | Parallel parametric batch render farm from a JSONL manifest |
| `--quiet` / `--json` | off | Silence logs or print machine-readable JSON stats |

#### Parametric Render Example (`--variables`)
```html
<script>
  const vars = window.__variables || { title: "Default Title" };
  document.getElementById("headline").textContent = vars.title;
</script>
```
```sh
arcamotion render template/index.html \
  --variables '{"title":"Launch Day — v0.3.0"}' \
  -o launch.mp4
```

### Other Subcommands
- `arcamotion check <page.html> [--start S] [--json]` — Audits JS runtime errors (`JS_ERROR`, exit `1`), off-canvas elements, missing `<img>` assets, unsupported CSS (`UNSUPPORTED_CSS`), unsupported SVG (`UNSUPPORTED_SVG`), and missing Linux WebGL2 libraries (`WEBGL2_UNAVAILABLE`).
- `arcamotion snapshot <page.html> --at 0,1.5,3 [-o preview]` — Exports still PNG frames at exact timestamps.
- `arcamotion sfx list` / `arcamotion sfx gen <preset> -d <sec> -o out.wav` — Lists and synthesizes 12 built-in 48 kHz stereo procedural SFX presets.
- `arcamotion skills list` / `arcamotion skills install [--agent ...]` — Lists and installs the bundled 19-skill AI Agent collection.
- `arcamotion cache stats [dir]` / `arcamotion cache clean [dir]` — Inspect or delete `.arcamotion-cache/`.
- `arcamotion doctor [--json]` — Reports live raster backend, WebGL2 backend, JS engine, CPU cores, and `ffmpeg` status.
- Add `--help` to any subcommand (`arcamotion render --help`, `arcamotion cache --help`, etc.) to print its usage without touching disk.

---

## 3. Caching & `.gitignore`

ArcaMotion stores content-addressed chunk MP4s in `.arcamotion-cache/` next to your composition. Each chunk key hashes:
- the full HTML source, linked CSS files, and `--variables` payload,
- asset sizes & modification times (`<img>`, `<script>`, `<audio>`, `@font-face`),
- output resolution, FPS, quality/codec/CRF, and sampled `Scene` display lists.

Any edit to HTML, CSS, or assets automatically invalidates affected chunks. Temporary `concat_*.txt` lists are cleaned up automatically after render.

Add `.arcamotion-cache/` to your project's `.gitignore`, or prune it anytime with:
```sh
arcamotion cache stats ./my-video
arcamotion cache clean ./my-video
```

---

## 4. Performance Profile (Honest Expectations)

- **Lightweight / typical motion graphics** (cards, kinetic typography, CSS `@keyframes`, GSAP, moderate shadows): **60–125 fps** (`1280×720`–`1920×1080`) on 4–8 CPU cores.
- **Heavy full-screen blur & frosted glass** (multiple large `filter: blur(70px)` orbs + 12× `backdrop-filter: blur(22px)` + `92px` shadows at `1080p`): **~10–11 fps** on CPU (`libx264`), or **~16.6 fps** with `--hw` VideoToolbox on Apple M3.
- **Quality tier tradeoff:** `-q standard` (`veryfast`, CRF 20) is ideal for rapid iteration; `-q high` (`medium`, CRF 16) increases `libx264` CPU time noticeably for final masters.

---

## 5. Optional Skia Rendering Backend (`--raster`) & `window.CanvasKit`

ArcaMotion keeps its tiny default binary (`~466 KB` macOS / `1.15 MB` Linux tarball) using the first-party C/NEON + CoreText/`stb` rasterizer. When browser-grade vector shaping, arbitrary path clipping, stroke caps/joins/dashes, `SkPathOps`, SkSL shaders, or Ganesh GPU acceleration are desired, drop the optional **`libarca_skia.{dylib,so}`** plugin next to `arcamotion` (or set `ARCAMOTION_SKIA_LIB`).

### Backend Modes (`--raster` or `ARCAMOTION_RASTER`)
| Mode | Behavior |
|---|---|
| `auto` (default) | Uses native fast-path; `arcamotion doctor` reports whether `libarca_skia` is installed. |
| `native` | Forces first-party C/NEON + CoreText (macOS) / `stb_truetype` (Linux). |
| `skia` / `skia-cpu` | Forces Skia CPU raster (`SkSurfaces::Raster`). Fails fast with exit `1` if plugin is missing. |
| `skia-gpu` | Forces Skia Ganesh GPU (Metal on macOS, surfaceless EGL/GLESv3 on Linux). Fails fast with exit `1` if plugin or GPU capability is missing. |

### Plugin Search Order (`dlopen`)
1. `$ARCAMOTION_SKIA_LIB`
2. `<arcamotion_dir>/libarca_skia.{dylib,so}`
3. `<arcamotion_dir>/../lib/libarca_skia.{dylib,so}`
4. `~/.local/lib/arcamotion/libarca_skia.{dylib,so}`
5. System loader paths (`libarca_skia.{dylib,so}`)

### Building `libarca_skia` Locally or via CI
- **Local:** `./skia-backend/build.sh` (downloads pinned `JetBrains/skia-pack` tag `m144-e2e6623374-4`; zero local `gn`/`ninja` needed).
- **CI:** Run the manual **Build Skia Plugin** GitHub Actions workflow (`.github/workflows/build-skia-plugin.yml`) for `macos-arm64` and `linux-x86_64`.
- **Linux runtime prerequisites (for `skia-gpu`):** `libfontconfig1 libfreetype6 libegl1 libgles2 libgl1-mesa-dri` (Debian/Ubuntu).

### `window.CanvasKit` Compatibility Shim
ArcaMotion exposes a lightweight built-in `window.CanvasKit` + `CanvasKitInit()` facade on both `native` and `skia` backends:
- `MakeSurface(w, h)`, `MakeSWCanvasSurface`, `MakeWebGLCanvasSurface`, `MakeCanvasSurface`
- `MakePaint()` (`setColor`, `setStyle`, `setStrokeWidth`, `setStrokeCap`, `setStrokeJoin`, `setAlphaf`, `setBlendMode`, `setShader`, `setPathEffect`)
- `MakePath()` / `Path.MakeFromSVGString(d)` (`moveTo`, `lineTo`, `quadTo`, `cubicTo`, `addRect`, `addRRect`, `addCircle`, `addOval`, `close`, `setFillType`, `op()`)
- `PathEffect.MakeDash`, `Shader.MakeLinearGradient` / `MakeRadialGradient` / `MakeSweepGradient`, `RuntimeEffect.Make(sksl)`
- Enums: `PaintStyle`, `StrokeCap`, `StrokeJoin`, `FillType`, `PathOp`, `TileMode`, `FilterMode`, `MipmapMode`, `BlurStyle`, `BlendMode`.
