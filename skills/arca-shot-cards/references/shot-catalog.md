# ArcaMotion Shot-Card Catalog (100+ Modular Recipes)

Every shot card below maps directly to native ArcaMotion primitives (HTML/CSS3, CSS 3D, SVG2 + `<filter>`, Canvas 2D, and Headless WebGL2).

## A. Openers & Visual Hooks
1. **spark-flood-open**: tiny accent dot pulses → stretches into a 2px rule → expands vertically to flood the full canvas into Scene 2's background.
2. **circle-match-iris**: small hero dot scales exponentially (`scale(0.01 -> 30)`) to reveal the next scene inside a circular iris.
3. **neon-frame-forerun**: crisp corner viewfinder brackets snap in from edges with mono timecode + resolution tag before hero enters.
4. **crash-zoom-punch**: hero title drops from `scale(2.6), opacity: 0` (`power4.in`) with a 70ms compression dip (`0.955`) on impact + `sfx:impact`.
5. **grain-dissolve-open**: dark surface reveals hero through rising contrast + animated film grain + radial spotlight bloom.
6. **curtain-split-open**: two opposing solid panels slide apart (`translateX(±100%)`, `expo.out`) revealing the product stage underneath.
7. **countdown-arc-scatter**: SVG circular progress ring counts `3-2-1` with radial burst ticks before scattering into the hero frame.
8. **spotlight-hero-card**: radial gradient beam sweeps across a dark stage to illuminate a floating hero card.

## B. Kinetic Typography Shots
9. **masked-line-rise**: each word wrapped in `overflow: hidden` rises from `translateY(115%) rotate(7deg)` to `0` (`expo.out`, `0.03s` char stagger).
10. **split-flap-word**: station-board letter flip using `.top`/`.bot` halves (`scaleY` + `clip-path: inset(...)` + width morph).
11. **flying-words-triplet**: 3 punchy words swap hard on the beat with alternating high-contrast palettes (dark/cream/accent).
12. **gradient-word-sweep**: highlight sweep moves across a headline shifting muted ink to crisp white/accent via `clip-path: inset`.
13. **marker-underline-title**: thick rounded accent highlighter bar grows (`scaleX(0 -> 1)`, `transform-origin: 0 50%`) behind or beneath the key phrase.
14. **letterspace-materialize**: title fades in while `letter-spacing` tightens from `+0.24em` to `-0.04em` (`cubicOut`).
15. **lead-word-zoom-assemble**: giant lead word scales down (`2.2 -> 1.0`) while supporting sentence slides cleanly into place beside it.
16. **document-typewriter-reveal**: monospace code/prompt reveals character-by-character with blinking solid block caret + `sfx:typewriter`.
17. **kinetic-outline-echo**: hero word backed by 3–5 tiled ghost copies shifting slowly in opposing horizontal directions.
18. **glitch-cycle-title**: 3 rapid 2-frame RGB/offset jitter swaps cycling through alternative words before locking onto the hero word + `sfx:glitch`.

## C. UI, Browser & Product Demo Shots
19. **browser-window-stage**: macOS traffic-light frame (`border-radius: 18px`, `box-shadow`, directional `border-bottom`) with animated URL bar, tabs, and live viewport.
20. **dual-terminal-race**: side-by-side `<pre>` terminals typing competing CLI commands simultaneously, paired with a bottom live progress HUD.
21. **editor-code-spotlight**: IDE sidebar tree + syntax-highlighted `<pre>` code + animated highlight selection box changing one word to trigger instant preview.
22. **cursor-flyover-click**: crisp SVG pointer travels along a curved arc (`sin(PI*p)`), pauses 80ms over a button, triggers `scale(0.94)` press + `sfx:click` + state change (`Done ✓`).
23. **collab-cursor-swarm**: 3–5 colored multiplayer cursor pills glide across a canvas editing different blocks simultaneously.
24. **glass-pill-dictation**: frosted pill (`backdrop-filter: blur(24px)`) expands horizontally while live dictated text types in and audio waveform bars bounce.
25. **hashtag-to-pill-materialize**: raw text tags snap into rounded colored UI pills with staggered `back.out` pop.
26. **doc-park-left-pill-deal**: main document parks at 60% width on the left while 4 summary feature pills deal in from the right.
27. **list-stack-press**: vertical stack of notification/feature rows cascades in, then compresses cleanly as the active item highlights.
28. **toast-slide-confirm**: floating status toast enters top-right with green/lime dot + `sfx:pop` after an interaction finishes.
29. **split-compare-wipe**: Chrome/Before vs After side-by-side comparison controlled by an animated vertical red divider and `clip-path: inset(0 R% 0 0)`.
30. **zoom-loupe-inspect**: circular magnified callout ring (`border-radius: 50%`, `overflow: hidden`) glides across a UI screenshot to inspect fine pixel detail.

## D. 3D Card Decks, Carousels & Spatial Moves
31. **deck-deal-flyin**: 6–8 feature cards deal out from center stack into a clean 4×2 Bento grid (`snap` ease, `12ms` stagger).
32. **bento-morph-regrid**: existing cards smoothly interpolate `left/top/width/height` between 4-column, 5-column, and 6-column editorial Bento layouts.
33. **carousel-3d-orbit**: Bento cards fold into a circular 3D ring (`perspective: 1700px`, `preserve-3d`, `translate3d + rotateY`) orbiting around a central 3D title.
34. **card-stack-fan**: 5 stacked cards fan open like a hand of playing cards around a bottom pivot (`transform-origin: 50% 120%`).
35. **magician-card-flourish**: hero card flips `rotateY(0 -> 180deg)` (`backface-visibility: hidden`) revealing a second face mid-arc.
36. **cloner-depth-echo**: 4 ghost copies trail behind a tilted hero window along `-Z` (`translateZ(-60px * i)`, decreasing opacity).
37. **crane-rise-reveal**: 3D-tilted stage (`rotateX(-28deg)`) rises from bottom (`translateY(600px -> 0)`) and levels flat as it settles.
38. **depth-layer-parallax**: background, midground UI, and foreground badges translate at `0.4x / 1.0x / 1.5x` rates during a lateral camera pan.
39. **graze-face-tour**: camera glides close along an angled 3D dashboard surface (`rotateY(-18deg)`) highlighting 3 metrics in sequence.
40. **3600-tile-webgl-wall**: WebGL2 instanced quad grid (`drawArraysInstanced`) pulls back from one full-screen frame into a towering 60×60 wall of frames.

## E. Data, HUD & Technical Visualizations
41. **chart-live-bars**: staggered vertical bars scale upward (`transform-origin: 50% 100%`) with the hero bar glowing in accent color.
42. **dataviz-landscape-open**: wide dashboard canvas opens with synchronized sparkline SVG draw-on + KPI counter spin-up.
43. **fui-hud-frame**: minimal viewfinder brackets, `SCENE 03 / 08`, live timecode `00:12:45`, and 60-cell progress strip pinned to bottom edge.
44. **gauge-readout-sweep**: SVG semicircular arc gauge fills smoothly (`stroke-dasharray`) while central tabular percentage counts up.
45. **integration-hub-map**: central product node with radial SVG bezier connectors lighting up (`glow-flyline-moves`) toward 6 integration tiles.
46. **timeline-playhead-scrub**: multi-track NLE timeline with ruler ticks, icon clips, easing curves, audio waveform bars turning accent color as the vertical playhead sweeps across.
47. **chip-grid-single-select**: 4×3 grid of option chips dims all non-selected items to 20% opacity while elevating and accenting the active chip.
48. **icon-field-colorize**: 5×3 matrix of monochrome SVG icons sweeps diagonally into full brand accent color.

## F. Vector, Filter & Procedural Showcase Shots
49. **draw-svg-trace**: vector illustration draws itself on via `stroke-dasharray` + vertex bounding box & anchor-point handles overlay.
50. **svg-goo-metaball**: SVG `<filter>` (`feGaussianBlur` + alpha-threshold `feColorMatrix` + specular `feComposite`) merges flying orbs into glossy liquid text.
51. **particle-dust-morph**: 5,000+ Canvas 2D `Path2D` strokes burst from Word A, swirl in 3D projection, and condense into Word B.
52. **webgl-liquid-glass**: WebGL2 hemisphere mesh with 7-band chromatic `refract()` bending an offscreen 2D Canvas typography texture.
53. **fracture-shatter-cut**: stage splits cleanly along clipped diagonal/grid tiles that scatter outward on impact.
54. **mosaic-reframe**: 12×5 sprite-atlas thumbnail grid (`background-size: 1200% 500%`) highlights modified frames in accent color.

## G. Transitions & Outros
55. **line-carry-transition**: a horizontal/vertical rule from Scene A slides across screen wiping Scene A into Scene B.
56. **gradient-wash-transition**: full-screen linear gradient panel sweeps across (`translateX(-100% -> 100%)`) masking an invisible scene cut behind it.
57. **shape-morph-bridge**: single SVG contour array morphs continuously (`play → heart → star → drop → playhead`) carrying the viewer across every scene.
58. **logo-shrink-wordmark-lockup**: centered hero mark shrinks smoothly to the left while the wordmark slides out from behind it, followed by accent underline + URL.
59. **impact-feedback-endcard**: final stat/tagline lands with hairline divider + crisp mono CTA held for 2 full seconds + soft `sfx:chime` ring-out.
