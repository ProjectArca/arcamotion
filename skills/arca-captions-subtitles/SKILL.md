---
name: arca-captions-subtitles
description: Kinetic captions & timed subtitle systems for ArcaMotion — Word Slam (kinetic-type), Karaoke active-word pills, Hormozi bold pop, Vox marker highlight, Comic speech bubbles, Cinema minimal subtitles, Typewriter mono, and native .srt/.vtt <track> rendering.
---

# ArcaMotion — Kinetic Captions & Timed Subtitles

Use this skill whenever adding **burned-in kinetic captions** (short reels, TikTok, Reels, YouTube Shorts, podcast clips) or **clean accessibility subtitles** (YouTube explainers, demos, tutorials).

## 1. Caption Chunking & Reading-Speed Rules

- **Vertical `9:16` (`1080×1920`)**: **`1 – 3 words` per slam/chunk** at `68–96px` bold display type. Never stack 4-line paragraphs on a phone screen!
- **Horizontal `16:9` (`1920×1080`)**: **`5 – 9 words` per line** (max 2 lines) at `40–52px`.
- **Reading Cadence**: Sync cue durations to **`~0.35 – 0.45 s` per word** (`~2.4 words/sec`).
- **Safe-Zone Placement**:
  - `9:16` Reels/TikTok/Shorts: Center captions vertically around **`y = 1240..1420 px`** (strictly above the `1500 px` platform caption/description overlay!).
  - `16:9` YouTube/Broadcast: Anchor bottom-center at **`bottom: 72..96 px`**.

## 2. Deterministic Cue Array Architecture

Drive any burned-in caption style cleanly from one timestamped cue array inside `window.film.seek(t)`:
```js
const CAPTIONS = [
  { t0: 0.2, t1: 1.4, words: ["YOUR", "BROWSER", "CRASHED"], hi: 2 },
  { t0: 1.5, t1: 2.8, words: ["AT", "99%", "AGAIN."], hi: 1 },
];
```
*(Or attach an external standard `.srt`/`.vtt` file with `<track src="captions.vtt">` for zero-JS native subtitle rendering!)*

## 3. Style Selector Summary

| Caption Style | Best For | Visual Signature |
|---|---|---|
| **`kinetic-type`** *(Word Slam)* | High-energy reels, `comic-ink`, `cyber-neon`, `minimal-mono` | 1–3 giant words slamming into center/lower-middle with scale overshoot + accent color word |
| **`karaoke-pill`** | Podcasts, talking-head explainers, `kurzgesagt-flat` | 3–5 word phrase where the active spoken word slides inside a vibrant highlight pill |
| **`hormozi-bold`** | Viral Reels/Shorts, creator hooks, `paper-collage` | Heavy uppercase (`84px`), thick dark stroke/shadow, spring pop, yellow/green emphasis word |
| **`vox-highlighted`** | Editorial essays, `vox-editorial`, documentaries | Clean serif/sans sentence with animated yellow highlighter marker (`scaleX(0 -> 1)`) |
| **`comic-bubble`** | `comic-ink` graphic novels & playful stories | Thick `#111` ink speech/caption box with hard offset shadow & comic yellow/white fill |
| **`minimal-subtitle`** | Product demos, Keynote films, cinema | Crisp white `40px` text over subtle translucent dark pill (`rgba(0,0,0,0.62)`) |
| **`typewriter-mono`** | Developer launches, CLI demos, `retro-crt`, `blueprint-cad` | Monospace green/cyan typing caption with deterministic blinking caret |
| **`vtt-track`** | Long-form tutorials, multi-language delivery | Native ArcaMotion `<track src="captions.vtt">` (zero JS required) |

## Deep References

- [references/caption-styles.md](references/caption-styles.md) — Complete drop-in HTML/CSS/JS implementations for all 8 caption styles + `.vtt` `<track>` integration.
