# ArcaMotion Motion Skills Collection

A curated, deduplicated, zero-bloat collection of **12 unified motion-graphics skills** designed specifically for AI coding agents working with **ArcaMotion** — consolidated from 35+ skills across 5 open-source motion-graphics repositories and rebranded end-to-end for native zero-Chromium rendering.

## Quick Install (For AI Coding Agents)

```sh
arcamotion skills list                           # view all 12 skills
arcamotion skills install                        # install to all detected agents + ~/.agents/skills
arcamotion skills install --agent claude         # ~/.claude/skills
arcamotion skills install --agent cursor         # ~/.cursor/skills
arcamotion skills install --agent codex          # ~/.codex/skills
arcamotion skills install --agent antigravity    # ~/.gemini/antigravity/skills
arcamotion skills install --agent opencode       # ~/.config/opencode/skills
arcamotion skills install --agent project        # ./.agents/skills (current repo)
```

## Skill Catalog (12 Unified Skills)

| Skill | Domain | Consolidated Sources |
| --- | --- | --- |
| [`arcamotion`](arcamotion/SKILL.md) | Core CLI, HTML/CSS3/SVG2/WebGL2/Lottie/SFX contract | Native ArcaMotion |
| [`arca-animation-principles`](arca-animation-principles/SKILL.md) | 12 principles, timing/spacing, easing physics, art direction | `iart-ai/animation-principles`, `iart-ai/motion-art-direction`, `vibe-motion/disney-animation-rule-skill` |
| [`arca-explainer-video`](arca-explainer-video/SKILL.md) | Clean demo (45–90s), one-take story (10–30s), hype reel (12–20s) | `iart-ai/explainer-video`, `Barty-Bart/explainer-{default,engaging,high-energy}` |
| [`arca-product-launch`](arca-product-launch/SKILL.md) | Repo, SaaS & brand launch films, real tokens, shot cards | `iart-ai/repo-launch-video`, `vibe-motion/brand-launch-video-star`, `Vincentwei1021/video-shotcraft` |
| [`arca-art-motion`](arca-art-motion/SKILL.md) | Storyboard lock, camera grammar, Vox/Kurzgesagt/3b1b/painterly, 6 failure gates | `alchaincyf/huashu-art-motion`, `vibe-motion/colorize` |
| [`arca-data-charts`](arca-data-charts/SKILL.md) | Exact charts, candlesticks, sequenced infographics, ruler meters, `--batch` | `iart-ai/chart-animation`, `iart-ai/animated-infographic`, `vibe-motion/{remotion-candlestick,ruler-progress-render}` |
| [`arca-logo-motion`](arca-logo-motion/SKILL.md) | Pixel → minimal smooth SVG → 20:50:30 logo reveal & alpha lockup | `vibe-motion/pixel2motion` |
| [`arca-broll-overlays`](arca-broll-overlays/SKILL.md) | Talking-head B-roll, `--alpha` lower thirds, SAM 2 subject separation | `iart-ai/{talking-head-b-roll,lower-thirds}`, `Barty-Bart/{motion-broll,object-separation}` |
| [`arca-creative-coding`](arca-creative-coding/SKILL.md) | Canvas 2D particles, CLI typer, spotlight, vinyl, cloth, audio-reactive | `iart-ai/javascript-animation`, `vibe-motion/{claude-typer,light-spotlight,procedural-fish,printed-curtain,remotion-vinyl,wechat-2d}` |
| [`arca-3d-webgl`](arca-3d-webgl/SKILL.md) | CSS 3D perspective, dolly-zoom illusion, GLSL ES 3.00 WebGL2, instancing, fisheye | `vibe-motion/{perspective-illusion,threejs-earth,3d-chladni,remotion-3d-ticker,fisheye-motion}` |
| [`arca-remotion-compat`](arca-remotion-compat/SKILL.md) | Frame-driven `window.Remotion` shim rendered zero-Chromium | `iart-ai/remotion-video` |
| [`arca-sound-design`](arca-sound-design/SKILL.md) | 12 procedural SFX + DSP chain, beat alignment, `-16 LUFS` verification | `Barty-Bart/sound-effects` (Vox method), `video-shotcraft`, native `arcamotion sfx` |

See [`CREDITS.md`](CREDITS.md) for upstream open-source attributions and licenses.
