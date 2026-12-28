# Art Style & Painterly Texture Recipes (CSS + SVG + Canvas)

Achieve tactile, museum-grade aesthetics inside ArcaMotion with zero external bitmap packs — using native SVG `<filter>` DAGs, layered CSS gradients, and Canvas 2D procedural brushwork.

## 1. Film Grain & Analog Paper Overlay
Attach a tiny SVG noise filter layer on top of `#stage` with `mix-blend-mode: overlay` and `opacity: 0.06` (static or subtly stepped at 12fps for organic cinema feel):
```html
<svg width="0" height="0" style="position:absolute">
  <filter id="paper-grain">
    <feTurbulence type="fractalNoise" baseFrequency="0.82" numOctaves="3" seed="2"/>
    <feColorMatrix type="saturate" values="0"/>
  </filter>
</svg>
<div style="position:absolute;inset:0;filter:url(#paper-grain);opacity:0.06;mix-blend-mode:overlay;pointer-events:none"></div>
```

## 2. Ukiyo-e / Woodblock Print
- **Palette**: Indigo `#1d3557`, vermilion `#e63946`, ochre `#e9c46a`, washi `#f4ecd8`.
- **Technique**: Thick organic ink outlines (`stroke="#1b1a17" stroke-width="4"`) + slight color-plate misregistration (`translate(2px, 1.5px)` on fill layer) + subtle wood-grain `feTurbulence(baseFrequency="0.02 0.25")`.

## 3. Bauhaus / Constructivist Poster
- **Palette**: Paper `#f2ede2`, signal red `#d92b2b`, cobalt `#1b4ca8`, mustard `#e8b624`, carbon `#141414`.
- **Technique**: Pure geometric primitives (quarter-circles, diagonal bars at `±30°`, heavy rules), `mix-blend-mode: multiply` overprint overlaps where red + yellow naturally form rich orange.

## 4. Risograph / Duotone Zine
- **Palette**: Fluorescent pink `#ff48b0` + medium blue `#0078bf` on cream `#f7f4ec`.
- **Technique**: Two offset duotone layers (`translate(-3px, 2px)` and `translate(3px, -2px)`) with `mix-blend-mode: multiply` + subtle halftone dot pattern (`radial-gradient(#0078bf 1.2px, transparent 1.3px)` at `background-size: 6px 6px`).

## 5. Watercolor / Sumi-e Wash
- **Technique**: Layered soft radial gradients distorted by an SVG displacement map:
```html
<filter id="ink-bleed">
  <feTurbulence type="fractalNoise" baseFrequency="0.035" numOctaves="4" result="n"/>
  <feDisplacementMap in="SourceGraphic" in2="n" scale="16" xChannelSelector="R" yChannelSelector="G"/>
  <feGaussianBlur stdDeviation="1.2"/>
</filter>
```
Animate `scale` or opacity slowly across beats for organic ink diffusion.

## 6. Blueprint / Architectural Technical Drawing
- **Palette**: Cyanotype `#0b2d5b`, grid lines `rgba(147, 197, 253, 0.16)`, white drafting ink `#f0f9ff`, dimension callouts `#38bdf8`.
- **Technique**: Dual repeating CSS grid (`20px` minor + `100px` major), SVG `stroke-dasharray` animated drafting reveals, hairline dimension arrows with exact monospace pixel/mm measurements.

## 7. Cyber-Glass / Optical Studio
- **Palette**: Void `#05070d`, frosted glass `rgba(255,255,255,0.06)`, specular hairline `rgba(255,255,255,0.22)`, caustic cyan `#22d3ee` & amber `#fbbf24`.
- **Technique**: Native `backdrop-filter: blur(28px)`, moving blurred background orbs, optional WebGL2 chromatic dispersion glass shader on hero centerpiece.

## 8. Retro CRT / Phosphor Terminal
- **Palette**: Deep CRT `#060d0a`, phosphor green `#33ff99` or amber `#ffb000`.
- **Technique**: Repeating 4px scanline overlay (`linear-gradient(rgba(0,0,0,0) 50%, rgba(0,0,0,0.28) 50%)`), soft phosphor `text-shadow: 0 0 12px rgba(51,255,153,0.6)`, subtle radial vignette at viewport corners.

## 9. Comic Ink / Graphic Novel (`comic-ink`)
- **Palette**: Warm comic paper `#fbf5e6`, heavy ink `#111111`, punch red `#ef233c`, pop yellow `#ffd60a`, comic cyan `#00bbf9`.
- **Technique**: Halftone Ben-Day dot field (`radial-gradient(rgba(17,17,17,0.14) 2px, transparent 2.2px)` at `background-size: 16px 16px`), thick `6px solid #111111` panel frames with hard zero-blur offset shadows (`12px 12px 0 #111111`), 12fps stepped Canvas 2D radial manga speedlines, and micro camera-shake slams.
