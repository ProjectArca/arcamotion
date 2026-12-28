# Transparent Alpha Delivery & NLE Compositing Guide

Everything required so ArcaMotion lower thirds and overlays drop straight onto video timelines with crisp edges and zero dark fringes.

## 1. Codec & Container Selection (`--alpha`)

| Target Workflow | Command Flags | Output | Notes |
|-----------------|---------------|--------|-------|
| **DaVinci Resolve / Premiere Pro / Final Cut Pro** | `--alpha --format mov --codec prores` | ProRes 4444 (`yuva444p10le`) | 10-bit alpha, instant scrubbing, broadcast standard |
| **OBS Studio / Web / Lightweight NLE** | `--alpha --format webm --codec vp9` | WebM VP9 (`yuva420p`) | Tiny file size, hardware decode in browsers & OBS |
| **After Effects / Frame-Exact Compositing** | `--alpha --format png-sequence` | RGBA PNG frames | Lossless 8-bit straight RGBA sequence |

---

## 2. Five Broadcast Lower-Third Styles

1. **Editorial Accent Bar (Default)**: `6px` vertical accent bar + dark frosted card (`rgba(10,14,23,0.88)`) + bold white name (`36px`) + muted role (`20px`). Works on 95% of interviews.
2. **Swiss Hairline Minimal**: No heavy card — crisp `1.5px` horizontal rule expanding left-to-right; name rises above the rule, role drops below (`overflow: hidden` split mask), backed by subtle feathered text shadow for light/dark footage.
3. **News Ticker / Pill Stack**: Two tight offset pills (`white-space: nowrap`) — upper pill in brand accent color (uppercase category/handle), lower pill in crisp white with dark ink name.
4. **Glassmorphism Studio**: `rgba(15, 23, 42, 0.65)` plate with subtle top specular border `rgba(255,255,255,0.22)` and soft drop shadow (note: `backdrop-filter` only blurs elements inside the HTML canvas, not underlying NLE video footage!).
5. **Chapter Title Card**: Centered or left-aligned upper/mid-screen index (`CHAPTER 02`) + bold headline with `2.5 s` hold for documentary/YouTube chapter breaks.

---

## 3. Common Alpha Pitfalls to Avoid

- **No `mix-blend-mode: screen/add` on transparent canvases**: Blend modes collapse against transparent pixels and lose alpha cleanly; use explicit `rgba(...)` glows instead.
- **Keep `white-space: nowrap` on pills**: Prevents long speaker names from wrapping awkwardly when passed via `--variables`.
- **Match timeline FPS**: If the host edit is `24`, `29.97/30`, or `60` fps, pass `-f 24`, `-f 30`, or `-f 60` so motion blur and duration align frame-for-frame.

---

## 4. Batch Rendering All Speakers (`speakers.jsonl`)

```jsonl
{"input":"lower-third.html","output":"out/01_lutfi.mov","variables":{"name":"Lutfi Ikbal Majid","role":"Creator of Arca & ArcaMotion","accent":"#38bdf8"}}
{"input":"lower-third.html","output":"out/02_sarah.mov","variables":{"name":"Sarah Chen","role":"Staff Graphics Engineer","accent":"#f59e0b"}}
```
```sh
arcamotion render --batch speakers.jsonl --alpha --format mov --codec prores -f 60
```
