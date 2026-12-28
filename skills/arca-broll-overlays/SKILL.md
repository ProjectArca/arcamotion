---
name: arca-broll-overlays
description: Create talking-head B-roll cutaways, transparent lower thirds, stream overlays, and local subject-separation (SAM 2) composites for ArcaMotion. Consolidated from talking-head-b-roll, lower-thirds, motion-broll, and object-separation.
---

# ArcaMotion — Talking-Head B-Roll, Lower Thirds & Subject Overlays

Design crisp motion-graphic B-roll timed to spoken words, broadcast-grade transparent lower thirds, and depth-layered composites where graphics pass cleanly behind a separated speaker.

## 1. Transparent Lower Thirds & Stream Overlays
Render directly with an alpha channel using ArcaMotion's `--alpha` flag (zero green-screen keying needed!):

```html
<!doctype html>
<html><head><style>
  * { margin:0; padding:0; box-sizing:border-box; }
  html, body { width:1920px; height:1080px; background:transparent; font-family:sans-serif; }
  #lt { position:absolute; left:96px; bottom:96px; display:flex; align-items:center; gap:18px;
        background:rgba(12,14,22,0.92); padding:20px 32px; border-radius:14px; border-left:6px solid #ff4d2e; }
  #name { font: 800 38px/1.1 sans-serif; color:#ffffff; }
  #role { font: 500 22px/1.2 sans-serif; color:#a1a1b5; margin-top:4px; }
</style></head>
<body>
  <div data-composition-id="lt" data-width="1920" data-height="1080" data-fps="60" data-duration="5">
    <div id="lt"><div><div id="name">Alex Rivera</div><div id="role">Principal Systems Engineer</div></div></div>
  </div>
  <script>
    const lt = document.getElementById('lt');
    lt.animate([
      { opacity: 0, transform: 'translateX(-60px)' },
      { opacity: 1, transform: 'translateX(0px)' }
    ], { duration: 450, easing: 'ease-out', fill: 'forwards' });
    lt.animate([
      { opacity: 1, transform: 'translateX(0px)' },
      { opacity: 0, transform: 'translateX(-40px)' }
    ], { delay: 4300, duration: 400, easing: 'ease-in', fill: 'forwards' });
  </script>
</body></html>
```

Export with real alpha channel:
```sh
arcamotion render lower-third.html --alpha -o lower-third.mov   # ProRes 4444 (yuva444p12le)
arcamotion render lower-third.html --alpha -o lower-third.webm  # WebM VP9 (yuva420p)
```

## 2. Talking-Head B-Roll Cutaways
- Place the recorded speaker footage natively using `<video src="speaker.mp4" data-start="0" data-trim-start="0">` and overlay timed callout cards, split panels, or full-screen B-roll cutaways using `data-start` and `data-duration` synchronized to transcript word timestamps.
- Always pair cutaways with subtle `<audio src="sfx:whoosh" data-volume="0.45">` and `<track src="transcript.vtt">` captions.
- Keep speaker safe zones clear: place side panels in the outer 38% or lower-third band (`y > 760px` at 1080p) so faces and eyes are never occluded.

## 3. Local Subject Separation (Behind-Subject Text & Graphics)
When text or motion graphics must pass **behind** a speaker or product:
1. Run local SAM 2 segmentation (`facebook/sam2.1-hiera-base-plus` on Apple Silicon MPS / CUDA, or `tiny` on CPU) to export a per-frame alpha mask video (`subject-alpha.mov`).
2. Layer cleanly inside ArcaMotion:
   - Layer 1 (`z-index: 1`): original background `<video src="clip.mp4">`
   - Layer 2 (`z-index: 2`): huge kinetic typography / motion graphics
   - Layer 3 (`z-index: 3`): separated foreground subject overlay
3. Verify alignment on 5 timestamps with `arcamotion snapshot` before final render.
