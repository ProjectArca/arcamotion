# 12-Dimension Composer Catalog (Elaborated)

Complete reference for every option across all 12 Grill Composer dimensions — engineered so one system handles short reels, product launches, YouTube explainers, paid ads, podcasts, data stories, and brand films.

---

## 1. Format (`format`)

| ID | Label | Typical Length | Primary Goal & Architecture |
|---|---|---|---|
| `short-reel` | Short Reel (TikTok / IG Reels / YT Shorts) | 15 – 60 s | Instant 0–2.5s hook, visual reset every 2.5–4s, bold safe-zone captions, loop or sharp CTA |
| `youtube-explainer` | YouTube / Editorial Explainer | 60 – 180 s | Deep narrative clarity, chapter beats, diagram/chart cutaways, calm reading holds |
| `product-launch` | Product / Repo Launch Film | 25 – 60 s | Authentic product design tokens, real UI/CLI proof, benchmark comparison, repo/site CTA |
| `brand-film` | Flagship Brand Manifesto | 30 – 60 s | Cinematic atmosphere, poetic pacing, SVG/WebGL2 hero visuals, 20:50:30 logo resolve |
| `social-ad` | Performance / Paid Social Ad | 15 – 30 s | Pain-point hook in 1.5s, 3 proof benefits, urgency/offer CTA card with clear offer badge |
| `podcast-clip` | Talking-Head / Podcast Highlight | 20 – 60 s | `<video>` footage + behind-subject kinetic hooks + floating B-roll cards + karaoke captions |
| `data-story` | Data Journalism / Infographic | 20 – 60 s | Exact scaled SVG/Canvas charts, candlestick/bar races, cited sources, `--variables` ready |
| `lyric-manifesto` | Kinetic Typography / Quote Reel | 10 – 45 s | Type-as-hero choreography, beat-synced color inversions, masked baseline slams |
| `tutorial-demo` | Clean Software / CLI Walkthrough | 45 – 90 s | Step-numbered workflow, smooth deterministic UI cursor, macro panel zoom, `<track>` captions |
| `logo-sting` | Brand Intro / Bumper Sting | 3 – 6 s | 20:50:30 geometric draw-on/assembly, specular glint, dual MP4 + `--alpha` ProRes 4444 |
| `lower-third-pack` | Broadcast Overlay / Nameplate Pack | 4 – 8 s | Transparent `--alpha` overlays driven by `--batch speakers.jsonl` |

---

## 2. Aspect Ratio & Safe Zones (`aspect`)

| ID | Resolution (`W × H`) | Safe Title Box (`x`, `y`, `w`, `h`) | Critical Platform Notes |
|---|---|---|---|
| `9:16` | `1080 × 1920` | `x: 72..900`, `y: 220..1460` | Reserve **right `180px`** (TikTok/Reels like/comment icons) and **bottom `420px`** (description/audio bar) |
| `16:9` | `1920 × 1080` | `x: 120..1800`, `y: 80..980` | Standard YouTube, Keynote, Twitter/X landscape, broadcast |
| `1:1` | `1080 × 1080` | `x: 80..1000`, `y: 80..1000` | LinkedIn feed, Instagram carousel, compact embeds |
| `4:5` | `1080 × 1350` | `x: 72..1008`, `y: 96..1230` | High-performing Instagram & LinkedIn vertical feed |
| `21:9` | `2560 × 1080` | `x: 180..2380`, `y: 90..990` | Anamorphic widescreen product trailers & hero banners |
| `4K` | `3840 × 2160` | Scale `16:9` coordinates `2×` | Pass `--resolution 4k` or author directly at `3840×2160` |

---

## 3. Length & Pacing Budget (`length`)

| Length | Scene / Beat Count | Spoken / Caption Word Budget | Visual Reset Cadence |
|---|---|---|---|
| `6 s` | 2 – 3 beats | 8 – 15 words | Every 2.0 s |
| `15 s` | 4 – 6 beats | 30 – 40 words | Every 2.5 s |
| `30 s` | 6 – 9 beats | 65 – 80 words | Every 3.0 – 3.5 s |
| `45 s` | 8 – 12 beats | 100 – 120 words | Every 3.5 – 4.5 s |
| `60 s` | 10 – 15 beats | 135 – 160 words | Every 4.0 – 5.0 s |
| `90 s` | 12 – 18 beats | 200 – 240 words | Every 5.0 – 7.0 s |

---

## 4. Run Mode (`run-mode`)

- **`grill-all`**: Interactive back-and-forth on every open decision before locking spec, script, snapshots, and final render.
- **`auto-after-script`**: Agent proposes the complete 12-field Spec Card + Beat-by-Beat Script -> waits **once** for user approval -> executes build, `check`, `snapshot`, sound pass, and final MP4 automatically.
- **`one-shot-auto`**: Zero pause; resolves all `Arca chooses` options and ships verified MP4 in one run.
- **`storyboard-only`**: Generates locked Spec Card, script, HTML, and keyframe PNG snapshots for creative review without encoding video.
- **`template-batch`**: Outputs reusable `window.__variables` template + `jobs.jsonl` for mass rendering (`arcamotion render --batch`).

---

## 5. Visual Style (`visual-style`)

| ID | Aesthetic Signature | Palette Anchor |
|---|---|---|
| `comic-ink` | Graphic-novel ink panels (`4px solid #111`), halftone Ben-Day dot fields, hard `#111` offset shadows (`8px 8px 0`), comic action gutters, bold uppercase display type | Warm cream `#fbf5e6`, ink `#111111`, punch red `#ef233c`, comic cyan `#00bbf9`, pop yellow `#ffd60a` |
| `vox-editorial` | Newsprint paper, serif + bold sans mix, yellow highlighter bars, cited source labels, annotated cutouts | `#f4efe6` / `#18181b` / `#fde047` / `#dc2626` |
| `kurzgesagt-flat` | Saturated jewel-tone geometric vectors, soft layered halos, zero outer strokes, playful depth | `#0b1026` / `#ff5c77` / `#ffc857` / `#2ec4b6` |
| `keynote-glass` | Obsidian or alabaster stage, hairline frosted glass bento cards (`backdrop-filter: blur`), tight sans tracking | `#07090f` / `#f8fafc` / `#38bdf8` |
| `swiss-ink-press` | Asymmetric `1px` Swiss grid rules, high-contrast serif + monospace index numbers (`01 / 08`) | `#f2eee5` / `#141414` / `#dc2626` |
| `3b1b-blackboard` | Pure blackboard, glowing parametric SVG curves (`stroke-dashoffset`), math notation | `#05070c` / `#58c4dd` / `#f4d35e` / `#fc6255` |
| `blueprint-cad` | Cyanotype drafting grid (`20px`/`100px`), white technical line drawings, dimension callouts | `#0b2d5b` / `#f0f9ff` / `#38bdf8` |
| `risograph-zine` | Two-ink offset overprint (`mix-blend-mode: multiply`), stipple halftone dots, tactile paper | `#f7f4ec` / `#ff48b0` / `#0078bf` |
| `retro-crt` | Scanlines, glowing phosphor green/amber terminal typography, subtle radial tube vignette | `#050a08` / `#33ff99` / `#ffb000` |
| `ukiyo-e` | Bold woodblock ink contours, slightly offset color fills, washi paper texture | `#f4ecd8` / `#1d3557` / `#e63946` / `#e9c46a` |
| `cyber-neon` | Dark obsidian + WebGL2 glowing rings + double-stage SVG neon bloom + chromatic split hits | `#05070e` / `#00e5ff` / `#ff2a85` |
| `paper-collage` | Torn/die-cut white sticker borders (`feMorphology dilate`), tilted layered cards, tactile shadows | `#efe9dc` / `#18181b` / `#f97316` |
| `minimal-mono` | Stark black & white editorial contrast with one razor-sharp surgical accent color | `#09090b` / `#fafafa` / `#ccff00` |
| `watercolor-wash` | Soft organic `feTurbulence` + `feDisplacementMap` ink bleed washes over textured paper | `#faf6f0` / `#264653` / `#e76f51` |

---

## 6. Edit Style (`edit-style`)

- **`fast-jump-cut`**: Crisp 0-frame or 3-frame hard cuts every `1.5–2.5 s` with scale punch (`1.00 -> 1.07`) on emphasis words.
- **`one-take-camera`**: Zero hard cuts; continuous `.world` camera pan/zoom carrying one visual anchor across all beats.
- **`beat-locked-hype`**: 124–136 BPM grid cuts, flash hits, overshoot springs (`easeOutBack`), rhythmic color inversions.
- **`documentary-calm`**: Still camera during complex diagrams, gentle `1.00 -> 1.04` push-in on quotes, `0.45 s` ease-out transitions.
- **`comic-panel-slam`**: Panels slam into comic-page grid slots with `rotate(±2deg -> 0deg)`, impact bounce, and radial speedlines.
- **`match-cut-morph`**: Shared shape/color floods the screen or morphs via SVG goo/clip-path directly into the next scene.
- **`split-screen-tempo`**: Top/bottom (`9:16`) or left/right (`16:9`) dynamic comparison panes sliding in counter-motion.
- **`whip-pan-kinetic`**: Fast `0.22 s` horizontal/vertical camera whip with brief peak-velocity blur handoff.

---

## 7. Hook Formulas (`hook-formulas`)

1. **`fake-ui`**: Opens with an unmistakable simulated OS/app moment (iMessage typing bubble, iOS notification stack, fake AI chat prompt, OS error dialog, Slack ping, or social comment reply).
2. **`bold-contrarian`**: Flips conventional wisdom in ≤ 6 words (`"Stop using browsers to render video."`).
3. **`stat-shock`**: Massive single verified number slams onto screen (`"466 KB."` / `"87% wasted."`).
4. **`broken-demo`**: Shows a painful failing workflow/progress bar stuck at 99%, then shatters it.
5. **`curiosity-gap`**: Opens an unanswered visual mystery paid off at the 80% climax.
6. **`visual-metaphor`**: Concrete moving object (dominoes, shrinking giant, bursting pipe) immediately illustrates the core thesis.
7. **`countdown-timer`**: Live ticking `00:03.00` deadline bar creating instant urgency.
8. **`text-behind-subject`**: Giant 220px keyword slides up behind a foreground speaker/product cutout.
9. **`before-after-wipe`**: Instant `clip-path` divider revealing ugly "Before" vs crisp "After" in the first 2.5 seconds.
10. **`pov-notification`**: First-person lockscreen/dashboard alert (`"You have 1 urgent deployment..."`).

---

## 8. Viral Frameworks (`viral-framework`)

- **`hook-retain-reward`**: 0–3s scroll-stop -> 3–80% escalating open loops & visual resets -> 80–100% satisfying payoff + shareable punchline.
- **`aida`**: Attention -> Interest -> Desire -> Action.
- **`pas`**: Problem -> Agitate -> Solve.
- **`bab-before-after-bridge`**: Life Before -> Vivid After -> The Bridge (how to get there).
- **`curiosity-loop`**: End sentence feeds seamlessly back into opening frame for infinite reel replays.
- **`contrarian-flip`**: Common Myth -> Why It Breaks -> Real Mechanism -> New Mental Model.
- **`open-loop-listicle`**: `"3 mistakes killing your..."` with persistent progress counter (`1/3`, `2/3`, `3/3`) saving the strongest item for `#3`.
- **`proof-first`**: Show the jaw-dropping finished result in the first 2 seconds, then rewind and explain how it was built.

---

## 9. Story Structures (`story-structure`)

- **`story-circle`** *(Dan Harmon 8-step)*: `1 You` -> `2 Need` -> `3 Go` -> `4 Search` -> `5 Find` -> `6 Take` -> `7 Return` -> `8 Change`.
- **`three-act`**: Setup (25%) -> Confrontation & Escalation (50%) -> Resolution & CTA (25%).
- **`pixar-spine`**: Once upon a time -> Every day -> Until one day -> Because of that (×2) -> Until finally -> Ever since then.
- **`heros-journey-mini`**: Ordinary World -> Call -> Trial -> Breakthrough -> Elixir/Takeaway.
- **`kishotenketsu`**: Ki (Intro) -> Shō (Development) -> Ten (Unexpected Twist/Contrast) -> Ketsu (Reconcile).
- **`problem-agitate-solve`**: Sharp Pain -> Real Cost of Ignoring It -> Clean Solution + Proof.
- **`chronological-journey`**: Day 1 -> Struggle -> Pivot -> Result Today.
- **`myth-vs-reality`**: Rapid alternating false belief vs hard evidence pairs culminating in one thesis.

---

## 10. FX Presets (`fx-preset`)

- **`clean-studio`**: Crisp shadows, subtle radial spotlight, zero distortion.
- **`comic-halftone-pop`**: Ben-Day halftone pattern, thick `4px` `#111` ink outlines, hard offset drop shadows, action burst stars.
- **`analog-cinema-grain`**: 12fps animated SVG `feTurbulence` film grain (`opacity: 0.05`) + warm vignette.
- **`cyber-glitch-rgb`**: SVG `feColorMatrix` + `feOffset` RGB split pulses + horizontal glitch displacement bursts.
- **`liquid-glass-goo`**: SVG `feGaussianBlur` + alpha-threshold `feColorMatrix` metaball transitions + frosted `backdrop-filter`.
- **`neon-bloom-pulse`**: Double-stage SVG `feGaussianBlur` + `feMerge` neon halo pulsing on musical beats.
- **`vhs-crt-scanline`**: Repeating `4px` scanlines + phosphor glow + occasional tracking jitter.
- **`paper-boil-2d`**: 8fps animated SVG `feDisplacementMap` hand-drawn ink wobble (`scale: 4`).

---

## 11. Extra Effects (`extra-effects`)

Combine `1–2` subtle extra effects max (never stack 5 at once):
- `speedlines` (radial manga/comic kinetic lines around hero frame)
- `camera-shake-micro` (2–6px damped decay on impact frames)
- `lens-flash-hits` (0.12s white/accent exposure pulse on major cuts)
- `sticker-cutout-border` (white `feMorphology dilate` die-cut sticker outline on props/cutouts)
- `floating-hud-telemetry` (corner timestamp `00:14.22`, beat index `04/08`, hairline crosshairs)
- `audio-reactive-eq` (32-bar visualizer driven by cue energy or `window.__arca_audio_peaks`)
- `3d-card-tilt` (`perspective(1400px) rotateX/Y` depth tilt on UI/feature cards)
- `spotlight-sweep` (moving diagonal volumetric cone or specular glint)
- `progress-bar-rail` (clean `4px` top/bottom completion bar boosting short-form watch retention)

---

## 12. Captions (`captions`)

- **`kinetic-type`** *(Word Slam)*: 1–3 oversized high-contrast words slamming onto screen with masked rise / scale punch on every beat.
- **`karaoke-pill`**: 3–5 words per line where the currently spoken word highlights inside a vivid color pill.
- **`hormozi-bold`**: Oversized heavy uppercase (`72–88px`) with thick black stroke/shadow, spring pop, and green/yellow keyword color emphasis.
- **`vox-highlighted`**: Editorial sentence with animated yellow marker sweep (`scaleX(0 -> 1)`) under key phrases.
- **`comic-bubble`**: Speech/thought comic callout bubble (`4px solid #111`, sharp tail pointer, hard offset shadow).
- **`minimal-subtitle`**: Clean 1–2 line cinema subtitle at bottom safe zone with subtle dark scrim.
- **`typewriter-mono`**: Progressive monospace terminal subtitle with blinking caret.
- **`vtt-track`**: Native ArcaMotion `<track src="captions.vtt">` timed subtitle rendering.
- **`none`**: Pure visual / title-card driven composition.

---

## 13. Characters & Cast (`characters`)

Always clarify whether the story features **no character**, a **solo female or male presenter**, a **mixed duo**, a **multi-character ensemble mix**, or a **human + mascot** pair — this directly sets framing, voiceover tone, dialogue bubbles, and SVG rig layout (see [vector-presenter-rig.md](vector-presenter-rig.md)):

| ID | Cast Composition | Framing & Staging Rule | Best Use Cases |
|---|---|---|---|
| **`none`** | Pure motion graphics / typography / UI / charts | Full-bleed stage (`100%` graphic canvas) | Product launches, data journalism, lyric reels, logo stings |
| **`single-female`** | Solo female vector presenter (e.g. *Nara*) | `16:9` left-third presenter + right two-thirds board; `9:16` lower presenter + upper board | Explainers, tutorials, educational YouTube, brand narration |
| **`single-male`** | Solo male vector presenter (e.g. *Raka*) | Same presenter-vs-board split; distinct silhouette (hair/jacket/glasses) | Developer walkthroughs, founder stories, SaaS demos |
| **`duo-mixed`** | 2-character dialogue (e.g. 1 female + 1 male facing each other) | Left/right split or alternating over-the-shoulder panels; color-coded speech bubbles (`yellow` vs `cyan`) | Myth-vs-reality debates, Q&A reels, customer-vs-engineer skits |
| **`ensemble-mix`** | 3–5 diverse characters (mixed genders, roles, outfits) | Team row, stepped comic panels, or active-speaker spotlight zoom (`scale: 1.06`, inactive dimmed `0.55`) | Team workflows, multi-persona SaaS explainers, group stories |
| **`human-plus-mascot`** | 1 human presenter (female or male) + 1 animated product mascot/bot | Human grounded at desk/stage; mascot hovers with squash-and-stretch + points to explainer widgets | Release trailers, playful onboarding, developer tool promos |
| **`mascot-only`** | Pure brand mascot / geometric character | Centered hero actor interacting directly with floating UI cards & charts | Brand films, consumer apps, Kurzgesagt-style science explainers |
| **`talking-head-real`** | Real recorded human `<video>` footage (+ optional SAM 2 cutout) | Route directly to `arca-talking-head-broll` | Podcast clips, founder updates, YouTube essays |
