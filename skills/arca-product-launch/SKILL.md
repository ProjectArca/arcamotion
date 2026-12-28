---
name: arca-product-launch
description: Direct and render cinematic product, SaaS, brand, and GitHub repository launch films in ArcaMotion using real product design tokens, authentic assets, modular shot-card choreography, and beat-locked storytelling. Consolidated from repo-launch-video, brand-launch-video-star, and video-shotcraft.
---

# ArcaMotion — Product, Brand & Repo Launch Films

Turn a real codebase, web app, or verified brand into a sharp 15–60 second launch film rendered natively in **ArcaMotion** — grounded in authentic product UI, real typography, and modular shot choreography.

## Core Principles
1. **Grow the visual language from the product itself**: inspect the product's CSS variables, fonts, border radii, surface colors, and real UI screenshots before designing a single frame. Never slap an unrelated generic "promo skin" onto a product.
2. **Real assets over fake drawings**: when showcasing a real UI or webpage, capture genuine 2× PNG/WebP screenshots or clean DOM reconstructions; sanitize any sensitive/private data first.
3. **Zero fabricated claims**: every stat, benchmark, CLI command, and feature name must come directly from the repo README, live product, or user brief.

## Three Production Workflows
- **Autonomous Launch Cut** (default when user gives a repo/URL and asks for a launch film): audit the repo/site → extract design tokens → write beat-locked storyboard → build ArcaMotion composition → run `check` + `snapshot` QA → render MP4.
- **Guided Co-Creation**: confirm (1) product brief & key hook, (2) visual direction & design tokens, and (3) shot list before rendering.
- **Single Shot Card**: build one standalone reusable hero shot (e.g., 3D deck fan, split-screen comparison wipe, terminal command race, spotlight card) for insertion into a larger edit.

## Shot-Card Vocabulary (ArcaMotion-Native Recipes)
Pick 5–8 contrasting shots; never repeat the same camera move twice in a row:
- **Browser / App Reveal**: full window frame (`box-shadow` + directional borders) scaling in with live cursor + DevTools/code inspection.
- **Split-Screen Before/After Wipe**: two layered screenshots clipped dynamically via `clip-path: inset(0% R% 0% 0%)` + glowing divider line.
- **3D Deck Deal / Carousel**: 6–8 UI feature cards fanning out via `perspective: 1700px`, `transform-style: preserve-3d`, `translate3d`, and `rotateY`.
- **Terminal / CLI Race**: dual terminal windows (`<pre>` monospace) typing real CLI commands with live blinking caret and synced bottom HUD progress bar.
- **Metric Counter & Proof**: large `font-weight: 900` tabular count-up + SVG sparkline or bar comparison.
- **3,600-Frame / Tile Wall Finale**: WebGL2 instanced quad grid (`drawArraysInstanced`) pulling back from one frame into an entire atlas wall.
- **Logo Lockup Outro**: SVG mark morph + display wordmark + real repo URL / CTA.

## Story & Pacing Arc (15–30s Launch Standard)
1. **Hook (0–3s)**: name the exact pain point or bold thesis immediately — never open with a slow logo fade.
2. **Reveal (3–7s)**: introduce the product name + crisp 1-line category definition.
3. **Proof in Action (7–20s)**: 3 rapid product micro-demos (real commands, real UI flows, real numbers).
4. **Climax & CTA (20–30s)**: visual crescendo + clean repo/site URL lockup.

## Verification Pipeline
```sh
arcamotion check launch/index.html --json
arcamotion snapshot launch/index.html --at 1,4,9,15,22,28 -o /tmp/launch_qa
arcamotion render launch/index.html -f 60 -q high -o launch-film.mp4
```

## Deep References

- [references/asset-authenticity.md](references/asset-authenticity.md) — Repo/product audit workflow, CSS design-token extraction, authentic CLI/UI capture rules, and zero-fabrication QA gates.
- [references/story-patterns.md](references/story-patterns.md) — Multi-act launch blueprints for Open-Source/Repo launches (25–35s), SaaS Product tours (30–45s), and Flagship "Star" brand films (45–60s).
- Pair with [../arca-shot-cards/SKILL.md](../arca-shot-cards/SKILL.md) for 59+ categorized modular shot-card recipes.
