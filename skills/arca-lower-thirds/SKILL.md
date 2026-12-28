---
name: arca-lower-thirds
description: Broadcast lower thirds, speaker nameplates, chapter titles, callout tickers, and transparent-alpha overlay graphics (--alpha ProRes 4444 / WebM VP9) for Premiere Pro, DaVinci Resolve, and Final Cut Pro via ArcaMotion.
---

# ArcaMotion Lower Thirds & Transparent Overlays

Use this skill for **speaker nameplates, broadcast lower thirds, live-stream/podcast badges, chapter headers, social handles, and NLE-ready transparent overlays** (`ProRes 4444` `.mov` or `VP9 + Alpha` `.webm`).

## Core Rules

1. **True Transparent Canvas**: Always set `html, body, #stage { background: transparent; }` when delivering overlays (`--alpha`). Never leave a dark `#000` background on `body`!
2. **Broadcast Title-Safe Placement**: Anchor bottom-left lower thirds inside `left: 96px..140px`, `bottom: 84px..120px` (at `1920×1080`) so YouTube scrub bars, platform UI chrome, and TV overscan never clip the speaker's name.
3. **Symmetrical Entry / Hold / Exit**:
   - **Enter (`0.0 – 0.65 s`)**: Accent vertical bar grows (`scaleY(0 -> 1)`), then name & role slide smoothly out of an `overflow: hidden` mask (`0.12 s` stagger).
   - **Hold (`0.65 – 4.2 s`)**: Dead still or ultra-subtle specular shimmer — never bounce or jitter while the audience is reading.
   - **Exit (`4.2 – 4.85 s`)**: Reverse mask retract cleanly back into the bar, then collapse bar (`scaleY(1 -> 0)`).
4. **Legibility Over Any Footage**: Because the underlying camera shot can swing from bright sky to dark studio, always back text with either a solid high-contrast pill/plate (`rgba(11, 15, 25, 0.88)` + `1px` border) or crisp soft drop shadow (`0 4px 18px rgba(0,0,0,0.65)`).
5. **Parametric Batch Generation**: Drive `name`, `role`, and `accent` from `window.__variables` so one template renders 20 speaker nameplates via `arcamotion render --batch speakers.jsonl --alpha`.

## Quick Render Commands

```sh
# Transparent ProRes 4444 (.mov) — Premiere Pro, Final Cut Pro, DaVinci Resolve
arcamotion render lower-third.html --alpha --format mov --codec prores -f 60 -o speaker_01.mov

# Transparent WebM VP9 (.webm) — OBS Studio, web players, lightweight NLE
arcamotion render lower-third.html --alpha --format webm --codec vp9 -f 60 -o speaker_01.webm

# Parametric override for one speaker
arcamotion render lower-third.html --alpha --format mov --codec prores \
  --variables '{"name":"Maya Lin","role":"Principal Systems Architect","accent":"#22d3ee"}' \
  -o maya_lin.mov
```

## Deep References & Starter Template

- [references/delivery-alpha.md](references/delivery-alpha.md) — Alpha compositing checklist, NLE import settings (Premiere/Resolve/FCP/OBS), 5 lower-third visual styles, and batch JSONL speaker pipeline.
- [templates/lower-third.html](templates/lower-third.html) — Verified, parametric, transparent-alpha lower-third composition ready to customize and render.
