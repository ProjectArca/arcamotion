---
name: arca-explainer-video
description: Create complete product and concept explainer videos in ArcaMotion across three proven pacing modes — clean narrated product demo (45–90s), one-take continuous workflow story (10–30s), or beat-locked high-energy hype promo (12–20s). Consolidated from explainer-video, explainer-default, explainer-engaging, and explainer-high-energy.
---

# ArcaMotion — Explainer Video Studio

Produce polished explainer films in pure HTML/CSS/SVG/JS rendered directly by **ArcaMotion** with zero browser overhead.

## Choose Your Mode

| Mode | Length | Best For | Visual & Pacing Signature |
| --- | --- | --- | --- |
| **1. Clean Demo** | 45–90s | SaaS walkthroughs, narrated explainers | Close-up rebuilt/captured UI, deliberate reading holds, smooth camera pans, voiceover + `<track>` captions. |
| **2. One-Take Story** | 10–30s | Feature spotlights, workflow tours | Zero hard cuts; one hero object or cursor travels continuously across every step of the workflow. |
| **3. High-Energy Hype** | 12–20s | Launch teasers, showreels, social hooks | 128 BPM beat-locked cuts, carried shape transitions (flood/wipe/morph), kinetic typography, HUD frame. |

## Brief & Authenticity Rules
1. Gather in **one** message: product name & real value prop, single takeaway, brand palette/fonts/logo, aspect ratio (`16:9` `1920×1080` or `9:16` `1080×1920`), duration, and voiceover/music choice.
2. **Never invent facts**: no fabricated metrics, customer counts, testimonials, or fake claims. Use real product copy and realistic UI sample data.
3. **One idea per scene**: keep on-screen headlines ≤ 8 words; give viewers 1.5–3s to read key lines.

## Scene Blueprint (High-Energy 15s / 128 BPM Example)
1. **0.0–2.0s Spark Open**: dark grid canvas → accent mark stretches into horizontal rule → floods full screen into Scene 2 background.
2. **2.0–4.2s Brand Slam**: heavy display title staggered letter-by-letter on 1/16 beats (`yPercent` masked rise) + concise mono kicker.
3. **4.2–7.5s Kinetic Triplet**: 3 crisp value-prop beats (2 beats each), swapping palette contrast (dark on cream → accent on dark → bold accent).
4. **7.5–10.5s Product Micro-Moment**: 3D-tilted UI card (`perspective` + `rotateY/X`) where cursor toggles a switch, fills a progress bar, and lands on `Done ✓`.
5. **10.5–13.0s Signature Visual / Proof**: animated chart/metrics (if real numbers exist) or procedural Canvas 2D / WebGL2 visual metaphor.
6. **13.0–15.0s End Card**: clean brand mark + tagline + URL typed in mono, held for 2 seconds.

## Audio & Captions (Native ArcaMotion)
- Layer procedural transitions directly in HTML:
  ```html
  <audio src="sfx:riser" data-start="0.8" data-duration="1.2" data-volume="0.65"></audio>
  <audio src="sfx:impact" data-start="2.0" data-duration="1.0" data-volume="0.85"></audio>
  <audio src="sfx:whoosh" data-start="4.1" data-duration="0.5" data-volume="0.7" data-fx="reverb=0.25"></audio>
  <audio src="sfx:pop" data-start="8.4" data-duration="0.3" data-volume="0.65"></audio>
  <audio src="voiceover.wav" data-start="0.0" data-volume="1.0"></audio>
  <track src="captions.vtt">
  ```

## Build & Verify
```sh
arcamotion check index.html
arcamotion snapshot index.html --at 0.5,2.5,5.5,9.0,14.0 -o /tmp/explainer_qa
arcamotion render index.html -f 60 -q high -o explainer.mp4
```

## Deep References & Starter Template

- [references/pacing-modes.md](references/pacing-modes.md) — Detailed timing blueprints for Clean Demo (45–90s), One-Take Story (10–30s), and High-Energy Hype (12–20s), plus deterministic UI cursor & world-camera rigs.
- [templates/hype-promo.html](templates/hype-promo.html) — Verified 12s 1080p60 beat-locked hype promo template with staggered stat cards and procedural SFX cues.
- [../arca-grill-composer/references/vector-presenter-rig.md](../arca-grill-composer/references/vector-presenter-rig.md) — Animated SVG human presenter rigs (female, male, mixed duo/ensemble), gestures, blink, and caption-synced lip-sync.
