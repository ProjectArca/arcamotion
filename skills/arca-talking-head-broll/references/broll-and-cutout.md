# Talking-Head B-Roll & Subject Separation Playbook

Practical workflows for turning raw talking-head footage into high-retention visual stories in ArcaMotion.

## 1. Six Talking-Head B-Roll Layouts

| Layout | Speaker Framing | Graphic Placement | Best Moment |
|--------|-----------------|-------------------|-------------|
| **1. Side Floating Card** | Full frame (`100%`) | Upper-left or upper-right card (`560×340px`, dark translucent glass) | Quick stat, book/repo reference, definition |
| **2. Asymmetric Split-Screen** | Speaker pushed left (`width: 44%`, cropped center) | Right `56%` canvas holds animated chart/code/UI | Explaining a diagram or code walkthrough |
| **3. Picture-in-Picture (PiP)** | Speaker shrinks to `320×320` circular/rounded badge in bottom-right | Full-screen `1920×1080` animated B-roll / demo | Sustained 6–15 s visual explanation |
| **4. Full-Frame Cutaway** | Speaker hidden (`opacity: 0`), voice continues uninterrupted | 100% stylized infographic or kinetic typography | Major thesis statement or visual metaphor |
| **5. Progressive Checklist Stack** | Full frame with subtle left vignette | 3–4 vertical pills appearing one-by-one as speaker enumerates | "There are three reasons..." beats |
| **6. Behind-Subject Depth Layer** | 3-layer sandwich (BG -> Massive Type -> Alpha Cutout) | Giant `220px` keyword sliding up behind shoulders | High-impact chapter intros & viral hooks |

---

## 2. Transcript-to-Timeline Cue Table Pattern

Structure every talking-head edit with a single declarative cue array synced to SRT/Whisper word timestamps:
```js
const CUES = [
  { id: "card-stat",  in: 2.40, out: 6.80, type: "side-card" },
  { id: "split-arch", in: 8.10, out: 15.50, type: "split" },
  { id: "cut-quote",  in: 17.00, out: 21.20, type: "cutaway" },
];
```
Always ease speaker layout transitions (`width`, `border-radius`, `transform`) over `0.45 s` (`easeOutQuart`) so shifting from Full Frame -> Split Screen feels buttery, never jerky.

---

## 3. Preparing Subject Cutouts (SAM 2 / RVM / `rembg`)

ArcaMotion composites alpha-channel PNG sequences or WebM/ProRes alpha video directly over middle layers:

```sh
# Option 1: Extract alpha foreground video using SAM 2 / RobustVideoMatting -> WebM VP9 alpha
ffmpeg -i speaker_fg_%04d.png -c:v libvpx-vp9 -pix_fmt yuva420p -b:v 4M speaker_fg.webm

# Option 2: Combine separate grayscale alpha matte + RGB footage into ProRes 4444 alpha
ffmpeg -i speaker.mp4 -i speaker_matte.mp4 \
  -filter_complex "[0:v][1:v]alphamerge" \
  -c:v prores_ks -profile:v 4444 -pix_fmt yuva444p10le speaker_fg.mov
```

Then stack in ArcaMotion HTML:
```html
<!-- Layer 1: Original background -->
<video src="speaker.mp4" style="position:absolute;inset:0;width:1920px;height:1080px;object-fit:cover"></video>
<!-- Layer 2: Huge kinetic title BEHIND the speaker -->
<div id="behind-title" style="position:absolute;inset:0;display:flex;align-items:center;justify-content:center;font-size:240px;font-weight:900;color:#38bdf8;">SCALE</div>
<!-- Layer 3: Alpha foreground speaker cutout IN FRONT of title -->
<video src="speaker_fg.mov" style="position:absolute;inset:0;width:1920px;height:1080px;object-fit:cover"></video>
```

---

## 4. Subtle Sticker Cutout Popups
Apply SVG `filter: url(#sticker)` (`feMorphology dilate` + white flood + drop shadow) to PNG cutout props (icons, portraits, hardware photos) so they pop off talking-head footage with tactile paper-collage energy.
