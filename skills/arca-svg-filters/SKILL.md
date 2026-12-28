---
name: arca-svg-filters
description: Native SVG <filter> DAG pipelines in ArcaMotion — liquid gooey metaballs, turbulence displacement, organic ink bleed, chromatic RGB split, neon bloom, film grain, and duotone color grading without Chromium.
---

# ArcaMotion SVG Filters & Optical FX

Use this skill when building **liquid gooey reveals, turbulence distortion, painterly ink/water ripples, film grain, chromatic aberration, glow bloom, or color-matrix grading** using ArcaMotion's native C SVG `<filter>` DAG engine (`pkg/raster/csrc/arca_svg_filter.c`).

## Supported Native SVG Filter Primitives

ArcaMotion executes real pixel-buffer SVG filter DAGs (`in`, `in2`, `result`) on both macOS and Linux with zero browser overhead:

| Primitive | Key Attributes | Best Use Cases |
|-----------|----------------|----------------|
| `<feGaussianBlur>` | `in`, `stdDeviation`, `result` | Soft bloom, glow layers, gooey pre-blur |
| `<feColorMatrix>` | `type="matrix\|saturate\|hueRotate"`, `values` | Alpha thresholding (metaball goo), RGB channel isolation, duotone/sepia grading |
| `<feTurbulence>` | `type="fractalNoise\|turbulence"`, `baseFrequency`, `numOctaves`, `seed` | Procedural paper grain, fire/smoke noise, liquid wave maps |
| `<feDisplacementMap>` | `in`, `in2`, `scale`, `xChannelSelector`, `yChannelSelector` | Heat haze, water refraction, hand-drawn ink wobble, glitch warp |
| `<feOffset>` | `dx`, `dy`, `in`, `result` | Chromatic RGB split, cast shadows, risograph misregistration |
| `<feComposite>` | `in`, `in2`, `operator="over\|in\|out\|atop\|xor\|arithmetic"`, `k1..k4` | Masking, sharp crisp foreground over filtered halo |
| `<feBlend>` | `in`, `in2`, `mode="normal\|multiply\|screen\|darken\|lighten"` | Additive neon bloom, multiply ink overprint |
| `<feMerge>` | `<feMergeNode in="..."/>` | Layering glow + crisp original `SourceGraphic` |
| `<feDropShadow>` | `dx`, `dy`, `stdDeviation`, `flood-color`, `flood-opacity` | Vector-accurate shadows conforming to arbitrary SVG/text shapes |
| `<feFlood>` / `<feMorphology>` | `flood-color`, `operator="erode\|dilate"`, `radius` | Solid color fills, sticker outlines, crisp stroke expansion |

## Performance Rules

1. **Scope Filters Tightly**: Apply `filter: url(#fx)` to the specific group/element — avoid running heavy `feTurbulence` + `feDisplacementMap` on a full `1920×1080` wrapper unless it's a low-octave film grain overlay.
2. **Animate Attributes Deterministically**: Update `stdDeviation`, `scale`, `dx`, or `baseFrequency` via `el.setAttribute(...)` inside `window.film.seek(t)`.
3. **Always Verify Visuals**: Run `arcamotion snapshot scene.html --at 1.5 -o preview.png` to inspect filter bounding boxes (`x="-20%" y="-20%" width="140%" height="140%"` prevents glow clipping!).

## Deep References

- [references/filter-recipes.md](references/filter-recipes.md) — 8 complete copy-paste SVG `<filter>` DAGs (liquid metaball goo, animated chromatic RGB split, neon double-bloom, organic ink/watercolor displacement, risograph duotone, film grain, sticker outline via `feMorphology`, and glitch scan-tear).
