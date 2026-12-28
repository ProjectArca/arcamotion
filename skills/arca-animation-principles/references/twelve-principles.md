# Disney's 12 Principles for Deterministic Procedural Animation

Treat physics and easing as raw inputs; tune spacing and poses for human perception.

## 1. Squash and Stretch
- Conserve area/volume: if `sy = 1 + k`, set `sx = 1 / (1 + k)`.
- Align stretch with velocity angle (`atan2(vy, vx)`) during fast travel; squash perpendicular to the contact surface on impact (`transform-origin: 50% 100%` for floor landings).

## 2. Anticipation
- Before a major launch or exit, counter-move `6–14%` in the opposite direction over `2–5 frames` (`33–85 ms`).
- Example: a card launching upward first dips `+14px` and compresses `scaleY(0.94)` before accelerating to `-400px`.

## 3. Staging
- One primary focal event per beat. Never compete with 3 simultaneous animations in different corners.
- Check readability in silhouette: squint at `arcamotion snapshot` stills — the main action should read in under 300ms.

## 4. Straight Ahead vs. Pose-to-Pose (Blocking)
- Always **block key poses** in a phase table first:
  `Rest -> Anticipation -> Launch -> Passing -> Apex/Hold -> Impact -> Overshoot -> Settle`.
- Keep all phase boundaries continuous in position unless an intentional hard cut or snap occurs.

## 5. Follow-Through and Overlapping Action
- Never stop every child element on the same frame.
- Stagger secondary children (subtitle, icon badge, shadow, border) by `40–110 ms` behind the parent with slightly lower damping (`z = 0.65` vs parent `z = 0.82`).

## 6. Slow In and Slow Out (Spacing)
- Spacing between consecutive frames communicates velocity: tightly packed frames = slow/heavy; wide gaps = fast/explosive.
- Use **asymmetric** curves: fast-out (`expo.out`) for entrances and snappy UI; fast-in (`power3.in`) for decisive exits.

## 7. Arcs
- Mechanical straight-line movement feels robotic. Add a parabolic or sinusoidal arc lift:
  `y = lerp(y0, y1, p) - Math.sin(Math.PI * p) * arcHeight`.

## 8. Secondary Action
- Add subtle reactions driven by the primary event (e.g., landing impact triggers a `3px` micro-shake, shadow widens `1.15x`, or adjacent pill shifts `6px` away and rebounds).

## 9. Timing
- Frame count defines perceived mass:
  - Light / crisp UI micro-interaction: `150–280 ms` (9–17 frames @60fps)
  - Standard card / headline entrance: `400–650 ms` (24–39 frames @60fps)
  - Heavy hero reveal / camera move: `800–1300 ms` (48–78 frames @60fps)

## 10. Exaggeration
- Push peak poses `15–25%` beyond literal realism (larger initial scale slam, steeper rotation tilt during motion), then settle cleanly onto an exact crisp grid.

## 11. Solid Drawing (Depth & Weight)
- Keep consistent perspective (`perspective: 1600px–2200px`), consistent light angle across shadows/highlights, and grounded contact anchors (anchored pivot never drifts during squash/stretch).

## 12. Appeal
- Clear contrast, confident typography (display 900 + monospace metadata), intentional negative space, and zero visual clutter.
