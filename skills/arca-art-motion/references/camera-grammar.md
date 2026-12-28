# Camera Grammar & Shot Composition

Motion graphics feel cinematic when the camera behaves like a physical lens rather than independent floating divs.

## 1. The 8 Core Camera Moves in ArcaMotion

Implement camera moves on a dedicated `.camera-rig` wrapper around `.world`:

| Move | Transform Formula | Emotional / Narrative Effect |
|------|-------------------|------------------------------|
| **Static Lock-off** | `scale(1) translate3d(0,0,0)` | Authority, clarity, data inspection |
| **Slow Push-In (Dolly In)** | `scale(1.00 -> 1.08)` linear or `easeInOutSine` | Builds intimacy, focus, rising tension |
| **Pull-Back (Reveal)** | `scale(1.35 -> 1.00)` `easeOutCubic` | Reveals wider context, scale, or system overview |
| **Lateral Pan / Truck** | `translate3d(-x, 0, 0)` `easeInOutQuart` | Timeline progression, cause -> effect, comparison |
| **Whip Pan** | Fast `translate3d` over 0.22s + directional `blur(10px)` at peak velocity | High-energy scene handoff |
| **Dutch / Subtle Tilt** | `rotate(-2.5deg -> 0deg)` | Dynamic instability resolving into order |
| **3D Crane / Tilt-Up** | `perspective(1200px) rotateX(22deg -> 0deg)` | Monumental product or UI stage reveal |
| **Rack Focus** | Foreground `blur(0px -> 10px)` + background `blur(10px -> 0px)` | Redirects viewer attention without moving layout |

---

## 2. Shot Size Hierarchy

Never keep every scene at the same visual scale. Alternate shot sizes across consecutive scenes to prevent flat "slide deck" monotony:

- **ELS (Extreme Long Shot)**: Full system map, constellation, or 3D grid filling viewport.
- **MS (Medium Shot)**: Complete hero card, app window, or chart with generous margin (`10%` breathing room on all sides).
- **CU (Close-Up)**: Macro crop (`1.6x–2.2x` zoom) onto one metric, button click, or typographic word.
- **ECU (Extreme Close-Up)**: Single icon stroke, glowing indicator dot, or numeral tick.

**Rule of Contrast**: Follow a Medium Shot with a Close-Up or Pull-Back — never three identical centered Medium-Shot cards in a row.

---

## 3. Framing & Safe Margins (1920×1080)

- **Action safe**: Keep all meaningful visuals inside `x: 96..1824`, `y: 54..1026` (5% margin).
- **Title safe**: Keep readable text inside `x: 160..1760`, `y: 90..990` (8.3% margin).
- **Rule of thirds**: Place focal subjects at `x = 640` or `x = 1280` when pairing a visual with left/right editorial typography.
- **Optical center**: Visually centered hero titles sit ~`24–36px` above exact mathematical `540px` (`y ≈ 508px`) so they don't feel bottom-heavy.

---

## 4. The 6 Anti-Slop Quality Gates

Inspect snapshots against these 6 failure modes before accepting any render:
1. **No Dead-Center Slide Deck**: Vary composition (asymmetric split, editorial grid, full-bleed macro, rule-of-thirds) across scenes.
2. **No Generic Purple/Neon Default**: Choose a deliberate, domain-authentic palette (paper, editorial ink, obsidian, warm parchment, blueprint).
3. **No Floating Soup**: Anchor elements to an invisible baseline grid, hairline dividers, or a real horizon/shadow plane.
4. **No Simultaneous Chaos**: At any timestamp `t`, at most **one** primary element should be doing a large travel move while secondary elements support or hold.
5. **No Unreadable Micro-Text**: Minimum `20px` for labels/captions and `28px+` for body copy at 1080p.
6. **No Abrupt Zero-Hold Ends**: Hold key states for at least `0.6–1.2 s` so the eye can absorb meaning before transitioning.
