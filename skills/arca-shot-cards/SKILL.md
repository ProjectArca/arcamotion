---
name: arca-shot-cards
description: Modular library of 100+ reusable motion-graphics shot-card recipes (openers, kinetic typography, UI/browser reveals, 3D card decks, data/HUD readouts, wipes/transitions, camera moves, and logo lockups) adapted for ArcaMotion. Consolidated and rebranded from video-shotcraft's 124-card gallery.
---

# ArcaMotion — Modular Shot-Card Library

Use shot cards as atomic building blocks to compose product promos, launch films, explainers, or standalone hero shots in **ArcaMotion**.

Read [references/shot-catalog.md](references/shot-catalog.md) for the complete categorized catalog of 100+ shot recipes mapped to native ArcaMotion primitives.

## How to Compose With Shot Cards
1. **Inherit motion grammar, re-skin visual tokens**: keep a card's timing, easing, staging, and choreography — always replace its fonts, colors, border radii, and copy with the target product's design system.
2. **Never repeat the same card category twice in a row**: alternate spatial scales (wide UI stage → tight kinetic type → 3D card deck → split-screen proof → minimal lockup).
3. **Bridge adjacent cards with a matching visual anchor**: carry a cursor, accent line, color flood, or iris circle out of Card N into Card N+1.
4. **Verify every shot standalone** via `arcamotion snapshot index.html --at <start+0.2>,<mid>,<end-0.2>` before chaining the full timeline.
