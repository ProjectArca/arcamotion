---
name: arca-talking-head-broll
description: Talking-head B-roll overlays, video-backed callouts, transcript-synced graphic cutaways, behind-subject typography, and SAM 2 / mask subject separation compositing in ArcaMotion.
---

# ArcaMotion Talking-Head B-Roll & Subject Separation

Use this skill when upgrading a talking-head video (YouTube essay, founder update, podcast clip, course lesson) with **synchronized B-roll cards, kinetic diagrams, behind-the-speaker typography, or split-screen callouts** using ArcaMotion's native `<video>` layer and `--alpha` export.

## Two Production Workflows

### Workflow A: Full Composite Inside ArcaMotion (`<video>` + Graphics)
Place the speaker's footage directly inside `#stage` using ArcaMotion's frame-accurate `<video>` layer:
```html
<video src="speaker.mp4" data-start="0" data-trim-start="12.5"
       style="position:absolute;inset:0;width:1920px;height:1080px;object-fit:cover;"></video>
```
Layer graphics, blur-backed side cards, or picture-in-picture zoom boxes right over the speaker, synchronized to the exact transcript timestamps (`t = 14.2 s`).

### Workflow B: Transparent B-Roll Overlay Pack (`--alpha`)
Render only the animated graphic cards/callouts on `background: transparent` (`--alpha --format mov --codec prores`) so the editor drops them on Track V2 in Premiere / Resolve / Final Cut.

## Subject Separation ("Text Behind Speaker") Sandwich

To place kinetic headlines, glowing rings, or data charts **behind** a talking head while keeping the speaker sharp in front:
1. **Layer 1 (Back)**: Original speaker footage (`speaker.mp4`) — or darkened/blurred background plate.
2. **Layer 2 (Middle)**: Animated typography / infographic / glowing aura (`z-index: 10`).
3. **Layer 3 (Front)**: Foreground matte cutout (`speaker_fg.webm` / alpha PNG sequence extracted via SAM 2, RVM, or `rembg` — `z-index: 20`).

## B-Roll Rhythm Rules (Ali Abdaal / Vox / MKBHD Style)

- **Pattern Interrupt Cadence**: Introduce a visual beat every `4 – 8 s` (subtle card, full-frame B-roll cutaway, highlight list, or 1.08× camera punch-in) — never clutter every second.
- **Speaker Eye-Line Respect**: Place floating callout cards in the **open negative space** opposite the speaker's face (usually upper-right or left third), never covering the speaker's eyes or mouth.
- **Word-Anchored Cueing**: Trigger each graphic `0.08 s` *before* the speaker says the anchor keyword so the animation finishes settling right on the emphasized syllable.
- **Subtle Sound Foley**: Pair B-roll pop-ins with ultra-light `sfx:pop` (`volume: 0.22`) or `sfx:swoosh` (`volume: 0.28`) — keep SFX `-18 dB` below voiceover so speech stays crystal clear.

## Deep References

- [references/broll-and-cutout.md](references/broll-and-cutout.md) — Transcript-to-timeline beat mapping, 6 talking-head B-roll layouts (split-screen, floating card, full cutaway, picture-in-picture, checklist stack, behind-subject text), and SAM 2 / FFmpeg matting commands.
- [../arca-grill-composer/references/vector-presenter-rig.md](../arca-grill-composer/references/vector-presenter-rig.md) — When no real camera footage exists, swap in a deterministic vector presenter rig (female, male, or mixed cast).
