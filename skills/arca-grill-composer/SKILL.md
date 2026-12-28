---
name: arca-grill-composer
description: Interactive 13-dimension Creative Director & Grilling Composer for ArcaMotion. Grills or auto-resolves Format, Aspect, Length, Run Mode, Characters/Cast (female, male, mixed duo/ensemble, mascot, or none), Visual Style, Edit Style, Hook Formula, Viral Framework, Story Structure, FX Preset, Extra Effects, and Captions, locks a Spec Card + Script, routes to specialized ArcaMotion skills, and builds verified MP4/alpha renders.
---

# ArcaMotion — Grill Composer (12-Dimension Creative Director)

Use this skill whenever the user wants to **plan, grill, direct, and compose a complete video from scratch** — whether a `9:16` viral short-reel, a `16:9` product launch film, a YouTube explainer, a paid social ad, a data story, a podcast clip, or a brand manifesto.

Instead of jumping blindly into generic HTML, Grill Composer locks **12 explicit production dimensions** (letting the user pick any subset and leaving the rest to **`Arca chooses`**), generates a beat-locked **Spec Card + Script**, and routes execution across the full **19-skill ArcaMotion collection**.

---

## 1. The 13 Composition Dimensions

Present or lock this exact **13-field Production Spec Card** before writing animation code:

```text
Format:           <short-reel | youtube-explainer | product-launch | brand-film | social-ad | podcast-clip | data-story | lyric-manifesto | tutorial-demo | logo-sting | lower-third-pack>
Aspect:           <9:16 | 16:9 | 1:1 | 4:5 | 21:9 | 4K>
Length:           <6s | 15s | 30s | 45s | 60s | 90s | 180s | custom>
Run mode:         <grill-all | auto-after-script | one-shot-auto | storyboard-only | template-batch>
Characters:       <none | single-female | single-male | duo-mixed | ensemble-mix | human-plus-mascot | mascot-only | talking-head-real | Arca chooses>
Visual style:     <comic-ink | vox-editorial | kurzgesagt-flat | keynote-glass | swiss-ink-press | 3b1b-blackboard | blueprint-cad | risograph-zine | retro-crt | ukiyo-e | cyber-neon | paper-collage | minimal-mono | watercolor-wash | Arca chooses>
Edit style:       <fast-jump-cut | one-take-camera | beat-locked-hype | documentary-calm | comic-panel-slam | match-cut-morph | split-screen-tempo | whip-pan-kinetic | Arca chooses>
Hook formulas:    <fake-ui | bold-contrarian | stat-shock | broken-demo | curiosity-gap | visual-metaphor | countdown-timer | text-behind-subject | before-after-wipe | pov-notification | Arca chooses>
Viral framework:  <hook-retain-reward | aida | pas | bab-before-after-bridge | curiosity-loop | contrarian-flip | open-loop-listicle | proof-first | Arca chooses>
Story structure:  <story-circle | three-act | pixar-spine | heros-journey-mini | kishotenketsu | problem-agitate-solve | chronological-journey | myth-vs-reality | Arca chooses>
FX preset:        <clean-studio | comic-halftone-pop | analog-cinema-grain | cyber-glitch-rgb | liquid-glass-goo | neon-bloom-pulse | vhs-crt-scanline | paper-boil-2d | Arca chooses>
Extra effects:    <speedlines | camera-shake-micro | lens-flash-hits | sticker-cutout-border | floating-hud-telemetry | audio-reactive-eq | 3d-card-tilt | spotlight-sweep | progress-bar-rail | none | Arca chooses>
Captions:         <kinetic-type | karaoke-pill | hormozi-bold | vox-highlighted | comic-bubble | minimal-subtitle | typewriter-mono | vtt-track | none | Arca chooses>
```

---

## 2. How the Grilling Protocol Works

### Step 1 — Intake & Smart Pre-Fill
- Read the user's topic, product, or script idea.
- Fill every dimension the user explicitly specified.
- For any dimension left blank or marked **`Arca chooses`** (or user's agent name, e.g. `Juno chooses`), resolve it intelligently using the **Auto-Choice Compatibility Matrix** in [references/style-and-fx-matrix.md](references/style-and-fx-matrix.md) so visual style, edit tempo, FX, and captions never clash.

### Step 2 — Respect the Chosen `Run mode`
| Run Mode | Workflow Behavior |
|---|---|
| **`grill-all`** | Ask concise clarifying questions on missing choices -> lock Spec Card -> approve Script -> approve Snapshots -> render final MP4. |
| **`auto-after-script`** | Output the locked **12-field Spec Card + Beat-by-Beat Script** in one crisp turn. Once the user says "go / lanjut / approve", autonomously build HTML, run `arcamotion check`, inspect `snapshot` stills, run sound pass, and render final MP4 without pausing again. |
| **`one-shot-auto`** | Resolve all `Arca chooses` fields immediately, print the Spec Card summary, and execute end-to-end straight to verified MP4. |
| **`storyboard-only`** | Deliver the locked Spec Card, full beat-by-beat script, visual direction brief, and keyframe PNG snapshots (skip full video render). |
| **`template-batch`** | Build a parametric `window.__variables` HTML template matching the Spec Card + a `jobs.jsonl` manifest for `arcamotion render --batch`. |

### Step 3 — Automatic Skill Routing (19-Skill Orchestration)
Once the Spec Card is locked, load only the exact skills needed for that recipe:
- **Core engine & QA**: [`arcamotion`](../arcamotion/SKILL.md) + [`arca-animation-principles`](../arca-animation-principles/SKILL.md)
- **Hook / Fake UI / Vertical `9:16`**: [`arca-viral-hooks`](../arca-viral-hooks/SKILL.md)
- **Captions (`kinetic-type`, `karaoke-pill`, `hormozi-bold`, etc.)**: [`arca-captions-subtitles`](../arca-captions-subtitles/SKILL.md) + [`arca-kinetic-typography`](../arca-kinetic-typography/SKILL.md)
- **Visual Style (`comic-ink`, `vox-editorial`, `swiss-ink-press`, etc.)**: [`arca-art-motion`](../arca-art-motion/SKILL.md)
- **Shot choreography**: [`arca-shot-cards`](../arca-shot-cards/SKILL.md)
- **Format specialists**: [`arca-explainer-video`](../arca-explainer-video/SKILL.md), [`arca-product-launch`](../arca-product-launch/SKILL.md), [`arca-data-charts`](../arca-data-charts/SKILL.md), [`arca-logo-motion`](../arca-logo-motion/SKILL.md), [`arca-lower-thirds`](../arca-lower-thirds/SKILL.md), [`arca-talking-head-broll`](../arca-talking-head-broll/SKILL.md)
- **FX & Render Pipelines**: [`arca-svg-filters`](../arca-svg-filters/SKILL.md), [`arca-creative-coding`](../arca-creative-coding/SKILL.md), [`arca-3d-webgl`](../arca-3d-webgl/SKILL.md), [`arca-remotion-compat`](../arca-remotion-compat/SKILL.md)
- **Sound Pass**: [`arca-sound-design`](../arca-sound-design/SKILL.md)

---

## 3. Non-Negotiable Execution Guardrails

1. **Aspect Resolution Lock**: Always set exact pixel dimensions on `html, body, #stage` AND `data-width` / `data-height` (`9:16` -> `1080×1920`, `16:9` -> `1920×1080`, `1:1` -> `1080×1080`, `4:5` -> `1080×1350`, `21:9` -> `2560×1080`).
2. **Word-Count Budget**: Cap spoken/caption script at **`2.3 – 2.7 words/second`** (`45s` -> ~`105–120 words`) so captions never blur past unreadably.
3. **Zero Silent Failures**: Always run `arcamotion check index.html` (must exit `0` with 0 warnings) + `arcamotion snapshot index.html --at ...` on Hook (1s), Midpoint (50%), Climax (80%), and CTA (95%) before delivering.

## Deep References

- [references/dimensions-catalog.md](references/dimensions-catalog.md) — Complete elaborated specification of all 13 dimensions (including Character & Cast options: female, male, mixed duo/ensemble, mascot, or none), pixel dimensions, platform safe zones, word budgets, and use-case presets.
- [references/vector-presenter-rig.md](references/vector-presenter-rig.md) — Complete **Vector Presenter Rig** guide: female/male/mixed-cast SVG character anatomy, 6 beat gestures (wave/point/present/think/compare/celebrate), deterministic blink, caption-synced lip-sync, head bob/tilt, and presenter-vs-board framing splits.
- [references/style-and-fx-matrix.md](references/style-and-fx-matrix.md) — Smart `Arca chooses` auto-pairing matrix plus CSS/SVG/Canvas recipes for `comic-ink` and all visual styles, edit styles, FX presets, and extra effects.
- [references/story-and-viral-blueprints.md](references/story-and-viral-blueprints.md) — Exact beat sheets & timing ratios for all 8 Story Structures (including Dan Harmon's 8-step Story Circle), 8 Viral Frameworks, and 10 Hook Formulas.
