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
| `background`, `background-color`, `background-image` | `#rgb`, `#rrggbb`, `#rrggbbaa`, `rgb()`, `rgba()`, named colors, `linear-gradient(...)`, `radial-gradient(...)` |
| `color` | any CSS color (inherited) |
| `border`, `border-width`, `border-color` | solid border width + color |
| `border-radius` | `px` or `%` |
| `box-shadow` | `ox oy blur [spread] color` (CSS outer border-box cutout) |
| `opacity` | `0.0` – `1.0` |
| `mix-blend-mode` | `normal`, `multiply`, `screen`, `overlay`, `darken`, `lighten`, `plus-lighter`, `difference` |
| `filter` | `blur(Rpx)`, `brightness()`, `contrast()`, `saturate()`, `grayscale()`, `invert()` |
| `backdrop-filter`, `-webkit-backdrop-filter` | `blur(Rpx)` (frosted glass clipped to rounded rect SDF) |
| `transform` | `translate()`, `translateX()`, `translateY()`, `translate3d()`, `scale()`, `scaleX()`, `scaleY()`, `rotate()`, `rotateZ()` |
| `font-family` | custom `@font-face`, `sans-serif`, `serif`, `monospace` (inherited) |
| `font-size`, `font-weight`, `line-height`, `letter-spacing` | lengths / numeric weights `100–900` / `bold` / `normal` (inherited) |
| `text-align` | `left`, `center`, `right` (inherited) |
| `text-transform` | `none`, `uppercase`, `lowercase` (inherited) |
| `white-space` | `normal`, `nowrap`, `pre`, `pre-wrap`, `pre-line` (inherited) |
| `animation`, `animation-{name,duration,delay,timing-function}` | `@keyframes` with `linear`, `ease`, `ease-in`, `ease-out`, `ease-in-out`, `cubic-bezier(...)`, `infinite` |

### Currently Unsupported (reported as warnings by `arcamotion check`)
- `object-fit`, `aspect-ratio`, `grid-template-areas`, `flex-wrap`, `clip-path`, `mask-image`, `text-shadow`, `background-clip: text`, `calc()`, media queries (`@media`), 3D perspective transforms (`rotateX`/`rotateY`/`perspective`), `<video>` source elements, and color emoji / CJK fallback fonts (unless explicitly loaded via `@font-face`).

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
| `--variables <JSON>` | none | Inject JSON payload into `window.__vars` for parametric batch renders |
| `--variables-file <path>` | none | Load JSON variables from a file into `window.__vars` |
| `--quiet` / `--json` | off | Silence logs or print machine-readable JSON stats |

#### Parametric Render Example (`--variables`)
```html
<script>
  const vars = window.__vars || { title: "Default Title" };
  document.getElementById("headline").textContent = vars.title;
</script>
```
```sh
arcamotion render template/index.html \
  --variables '{"title":"Launch Day — v0.2.1"}' \
  -o launch.mp4
```

### Other Subcommands
- `arcamotion check <page.html> [--start S] [--json]` — Audits off-canvas elements, missing `<img>` assets, and unsupported CSS properties (`UNSUPPORTED_CSS`).
- `arcamotion snapshot <page.html> --at 0,1.5,3 [-o preview]` — Exports still PNG frames at exact timestamps.
- `arcamotion cache stats [dir]` / `arcamotion cache clean [dir]` — Inspect or delete `.arcamotion-cache/`.
- `arcamotion doctor [--json]` — Reports live raster backend, JS engine, CPU cores, and `ffmpeg` status.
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
