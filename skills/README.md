# ArcaMotion Motion Skills Collection

A curated, zero-bloat collection of **19 specialized motion-graphics skills** backed by **33 deep `references/` guides and 3 verified HTML `templates/`** (55 files total) — engineered specifically for AI coding agents working with **ArcaMotion**.

Audited, merged, and rebranded end-to-end from 35+ upstream skills across 5 open-source motion-graphics repositories for native zero-Chromium rendering (HTML5/CSS3, SVG2 + `<filter>` DAG, CSS 3D, Canvas 2D, Headless WebGL2, Lottie v5, `<video>`, `<track>`, and 48 kHz procedural SFX).

## Quick Install (For AI Coding Agents)

```sh
arcamotion skills list                           # view all 19 skills
arcamotion skills install                        # install to all detected agents + ~/.agents/skills
arcamotion skills install --agent claude         # ~/.claude/skills
arcamotion skills install --agent cursor         # ~/.cursor/skills
arcamotion skills install --agent codex          # ~/.codex/skills
arcamotion skills install --agent antigravity    # ~/.gemini/antigravity/skills
arcamotion skills install --agent opencode       # ~/.config/opencode/skills
arcamotion skills install --agent project        # ./.agents/skills (current workspace)
```

Every skill installs cleanly with its full `SKILL.md`, `references/`, and `templates/` directories.

## Skill Catalog (19 Curated Skills + Deep References)

| # | Skill | Domain & Focus | Bundled References & Templates |
|---|-------|----------------|--------------------------------|
| 1 | [`arcamotion`](arcamotion/SKILL.md) | Core CLI, HTML/CSS3/SVG2/WebGL2/Lottie/SFX runtime contract | [`engine-api.md`](arcamotion/references/engine-api.md), [`starter.html`](arcamotion/templates/starter.html) |
| 2 | [`arca-grill-composer`](arca-grill-composer/SKILL.md) | **13-Dimension Creative Director & Grilling Composer** (Format, Aspect, Length, Run Mode, Characters/Cast, Visual/Edit Style, Hooks, Viral Framework, Story Structure, FX, Captions + `Arca chooses`) | [`dimensions-catalog.md`](arca-grill-composer/references/dimensions-catalog.md), [`vector-presenter-rig.md`](arca-grill-composer/references/vector-presenter-rig.md), [`style-and-fx-matrix.md`](arca-grill-composer/references/style-and-fx-matrix.md), [`story-and-viral-blueprints.md`](arca-grill-composer/references/story-and-viral-blueprints.md) |
| 3 | [`arca-viral-hooks`](arca-viral-hooks/SKILL.md) | Vertical `9:16` retention, 10 scroll-stopper hook formulas & 7 Fake UI kits | [`fake-ui-kits.md`](arca-viral-hooks/references/fake-ui-kits.md), [`hook-formulas.md`](arca-viral-hooks/references/hook-formulas.md) |
| 4 | [`arca-captions-subtitles`](arca-captions-subtitles/SKILL.md) | 8 kinetic caption styles (`kinetic-type` Word Slam, karaoke pill, Hormozi, comic bubble, Vox, `.vtt`) | [`caption-styles.md`](arca-captions-subtitles/references/caption-styles.md) |
| 5 | [`arca-animation-principles`](arca-animation-principles/SKILL.md) | Disney's 12 principles, easing/spring physics, art direction | [`twelve-principles.md`](arca-animation-principles/references/twelve-principles.md), [`easing-curves.md`](arca-animation-principles/references/easing-curves.md), [`direction-playbook.md`](arca-animation-principles/references/direction-playbook.md) |
| 6 | [`arca-shot-cards`](arca-shot-cards/SKILL.md) | Modular shot-card library covering 124 kinetic patterns | [`shot-catalog.md`](arca-shot-cards/references/shot-catalog.md) (59 categorized recipes) |
| 7 | [`arca-explainer-video`](arca-explainer-video/SKILL.md) | Clean demo (45–90s), one-take story (10–30s), hype reel (12–20s) | [`pacing-modes.md`](arca-explainer-video/references/pacing-modes.md), [`hype-promo.html`](arca-explainer-video/templates/hype-promo.html) |
| 8 | [`arca-product-launch`](arca-product-launch/SKILL.md) | Repo, SaaS & flagship brand launch films with real tokens | [`asset-authenticity.md`](arca-product-launch/references/asset-authenticity.md), [`story-patterns.md`](arca-product-launch/references/story-patterns.md) |
| 9 | [`arca-art-motion`](arca-art-motion/SKILL.md) | Camera grammar, 8 visual grammars, `comic-ink` + painterly FX | [`camera-grammar.md`](arca-art-motion/references/camera-grammar.md), [`visual-grammars.md`](arca-art-motion/references/visual-grammars.md), [`art-style-recipes.md`](arca-art-motion/references/art-style-recipes.md), [`color-palettes.md`](arca-art-motion/references/color-palettes.md) |
| 10 | [`arca-kinetic-typography`](arca-kinetic-typography/SKILL.md) | Masked rises, odometer counters, Ink Press Swiss monograph, captions | [`type-choreography.md`](arca-kinetic-typography/references/type-choreography.md) |
| 11 | [`arca-data-charts`](arca-data-charts/SKILL.md) | Exact bar/line/candlestick charts, ruler meters, `--variables` & `--batch` | [`chart-recipes.md`](arca-data-charts/references/chart-recipes.md), [`data-pipeline.md`](arca-data-charts/references/data-pipeline.md) |
| 12 | [`arca-logo-motion`](arca-logo-motion/SKILL.md) | Pixel → minimal SVG → 20:50:30 logo reveal & `--alpha` lockups | [`motion-personality.md`](arca-logo-motion/references/motion-personality.md), [`reveal-patterns.md`](arca-logo-motion/references/reveal-patterns.md) |
| 13 | [`arca-svg-filters`](arca-svg-filters/SKILL.md) | Native C SVG `<filter>` DAGs: gooey metaballs, RGB split, neon bloom, grain | [`filter-recipes.md`](arca-svg-filters/references/filter-recipes.md) |
| 14 | [`arca-lower-thirds`](arca-lower-thirds/SKILL.md) | Broadcast nameplates, chapter titles, `--alpha` ProRes 4444 / VP9 | [`delivery-alpha.md`](arca-lower-thirds/references/delivery-alpha.md), [`lower-third.html`](arca-lower-thirds/templates/lower-third.html) |
| 15 | [`arca-talking-head-broll`](arca-talking-head-broll/SKILL.md) | `<video>` B-roll layouts, transcript cues, SAM 2 behind-subject matte | [`broll-and-cutout.md`](arca-talking-head-broll/references/broll-and-cutout.md) |
| 16 | [`arca-creative-coding`](arca-creative-coding/SKILL.md) | Deterministic Canvas 2D: spotlight, vinyl, cloth, fish, CLI typer, Chladni | [`procedural-motifs.md`](arca-creative-coding/references/procedural-motifs.md) |
| 17 | [`arca-3d-webgl`](arca-3d-webgl/SKILL.md) | CSS 3D `preserve-3d` & dolly-zoom + headless GLSL ES 3.00 WebGL2 shaders | [`css3d-and-perspective.md`](arca-3d-webgl/references/css3d-and-perspective.md), [`webgl2-shaders.md`](arca-3d-webgl/references/webgl2-shaders.md) |
| 18 | [`arca-remotion-compat`](arca-remotion-compat/SKILL.md) | Built-in `window.Remotion` shim rendered zero-Chromium | [`api-and-patterns.md`](arca-remotion-compat/references/api-and-patterns.md) |
| 19 | [`arca-sound-design`](arca-sound-design/SKILL.md) | 12 procedural SFX + DSP chain, beat spotting, `-16 LUFS` verification | [`sound-pass-playbook.md`](arca-sound-design/references/sound-pass-playbook.md), [`procedural-sfx-dsp.md`](arca-sound-design/references/procedural-sfx-dsp.md) |

See [`CREDITS.md`](CREDITS.md) for upstream open-source attributions and licenses.
