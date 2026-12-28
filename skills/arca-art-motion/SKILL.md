---
name: arca-art-motion
description: Direct painterly, editorial, and stylized motion graphics in ArcaMotion — featuring storyboard discipline, camera-movement grammar, visual styles (Vox editorial, Kurzgesagt flat vector, 3Blue1Brown math, whiteboard sketch, kinetic type, painterly art eras), color grading, and the 6 anti-slop failure gates. Consolidated and rebranded from huashu-art-motion and colorize.
---

# ArcaMotion — Art Motion, Camera Grammar & Editorial Styles

Act simultaneously as **director, storyboard artist, animator, and editor** — drawing with code in ArcaMotion. The goal: every shot has a concrete visual subject in motion, one unified visual style from frame 1 to the final frame, and purposeful camera choreography.

## 1. Storyboard-First Discipline

Before writing animation code, draft a shot table locking:
- **Style Lock (1 sentence)**: one coherent visual world for the entire film.
- **Palette Lock (3–6 hex colors)**: warm paper/ink, editorial newsprint, muted museum tones, or high-contrast bold — never default blue-purple AI slop.
- **Shot Table Columns**: `Time | Concrete Object (Noun) | Action (Verb) | Camera Move | On-Screen Text (≤ 8 words) | Technique`.
- **Opening 3-second rule**: open on a concrete visual action (hands, object, mechanism), not a generic centered title slide.
- **Text-led shot cap**: keep pure-typography shots ≤ 30% of runtime; adjacent shots must vary composition while preserving the same style.

## 2. Director's Camera Grammar

Camera motion is **punctuation**, never wallpaper:
- **Hold when clear**: when the subject itself is animating (lines drawing, curves growing, text being read), keep the camera **still**.
- **Slow for transitions, fast for accents**: slow push-in (`1.0 → 1.06`) guides attention; pan links two objects; pull-out reveals context. Fast crash-zooms or snap-ins are reserved for 2–4 climax accents per film.
- **Push and pull (never 3 zooms in a row)**: alternate push-in → lateral pan / pull-out / hard scale cut so the edit breathes smoothly.
- **Living canvas for painterly styles**: in artistic/illustrated scenes, keep 1 primary action + 2 subtle ambient loops (drifting clouds, swaying foliage, brushwork shimmer) alive continuously rather than cross-fading static images.

## 3. Visual Grammar Selector (ArcaMotion Native)

| Topic / Intent | Visual Grammar | ArcaMotion Implementation |
| --- | --- | --- |
| Mechanisms, math, algorithms | **3B1B / Whiteboard** | SVG `stroke-dasharray` draw-on, geometric coordinate axes, dark slate or warm paper canvas. |
| Journalism, investigations, history | **Vox Editorial Desk** | Real photos/documents (`<img>`) pinned onto textured paper with highlighter bars, callout lines, and torn-label tags. |
| Science, systems, world-building | **Kurzgesagt Flat Vector** | Layered geometric SVG shapes, clean gradients, orbital arcs, bold shadows, cohesive 5-color palette. |
| Painterly / Fine Art Eras | **Procedural Brush Canvas** | Seeded Canvas 2D stroke generators (impasto, ink wash, woodblock, pixel art, stained glass) + SVG `<filter>` grain/displacement. |
| Statements, hooks, quotes | **Kinetic Typography** | Staggered per-character masked reveals (`overflow: hidden` + `yPercent`), weight contrasts, rhythmic cuts. |
| Film look / Grading | **Colorize & LUT Pass** | CSS `filter: contrast() saturate() brightness()` + Canvas 2D/WebGL2 color LUT grading, subtle vignette & film grain. |

## 4. Six Failure Modes to Reject Before Delivery
1. **Slide-deck PPT syndrome**: fixed header/footer frame, bullet points fading in one by one, identical slow zoom on every shot, ending on a centered quote card.
2. **Copying demo compositions**: learn techniques from references, but redesign layout and metaphors for the new subject.
3. **Abstract nouns without objects**: if a shot row has no concrete visual object + verb, redesign it before coding.
4. **Dead backgrounds / empty frames**: scale primary subjects to command 50%+ of frame area; avoid long empty dark holds.
5. **Re-drawing real assets poorly**: when real screenshots, photos, or footage exist, display them full-bleed and annotate them cleanly.
6. **AI-slop collage**: mixing clashing styles per shot, blue-purple neon backgrounds, or generic cartoon robots/smiling coins.

## Verify Every Film
```sh
arcamotion check index.html
arcamotion snapshot index.html --at 0.5,3,6,9,12 -o /tmp/art_qa
arcamotion render index.html -f 30 -q high -o art-motion.mp4
```

## Deep References

- [references/camera-grammar.md](references/camera-grammar.md) — The 8 physical camera moves, shot-size contrast rules, 1080p safe margins, and the 6 anti-slop failure gates.
- [references/visual-grammars.md](references/visual-grammars.md) — Complete style guides for 8 editorial & explainer grammars (Vox, Kurzgesagt, 3Blue1Brown, Keynote, Financial Times, Whiteboard, Ink Press Swiss, Kinetic Type).
- [references/art-style-recipes.md](references/art-style-recipes.md) — 8 tactile painterly & print recipes (film grain, Ukiyo-e, Bauhaus, Risograph, Sumi-e watercolor, Blueprint, Cyber-Glass, CRT).
- [references/color-palettes.md](references/color-palettes.md) — 8 broadcast-calibrated dark & light palettes engineered to survive H.264 YUV 4:2:0 compression cleanly.
