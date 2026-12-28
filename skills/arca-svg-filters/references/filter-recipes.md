# Native SVG `<filter>` DAG Recipes

All 8 recipes below run natively on ArcaMotion's C SVG filter engine (`macOS` & `Linux`) and animate smoothly inside `window.film.seek(t)`. Always set generous filter bounds (`x="-20%" y="-20%" width="140%" height="140%"`) so blurs and offsets never clip at element edges.

## 1. Liquid Gooey Metaballs (Morphing Shapes & Text)
```html
<svg width="0" height="0" style="position:absolute">
  <filter id="goo" x="-20%" y="-20%" width="140%" height="140%">
    <feGaussianBlur in="SourceGraphic" stdDeviation="12" result="blur"/>
    <feColorMatrix in="blur" mode="matrix"
      values="1 0 0 0 0
              0 1 0 0 0
              0 0 1 0 0
              0 0 0 24 -10" result="goo"/>
    <feComposite in="SourceGraphic" in2="goo" operator="atop"/>
  </filter>
</svg>
```
**Animate**: Move child circles/pills within `12–36px` of each other; they bridge with smooth liquid surface tension. To morph Word A into Word B, cross-fade their opacities while peaking `stdDeviation` from `0 -> 10 -> 0`.

## 2. Animated Chromatic Aberration (RGB Channel Split)
```html
<svg width="0" height="0" style="position:absolute">
  <filter id="rgb-split" x="-10%" y="-10%" width="120%" height="120%">
    <feColorMatrix in="SourceGraphic" type="matrix"
      values="1 0 0 0 0  0 0 0 0 0  0 0 0 0 0  0 0 0 1 0" result="r"/>
    <feColorMatrix in="SourceGraphic" type="matrix"
      values="0 0 0 0 0  0 1 0 0 0  0 0 0 0 0  0 0 0 1 0" result="g"/>
    <feColorMatrix in="SourceGraphic" type="matrix"
      values="0 0 0 0 0  0 0 0 0 0  0 0 1 0 0  0 0 0 1 0" result="b"/>
    <feOffset id="off-r" in="r" dx="-6" dy="0" result="r2"/>
    <feOffset id="off-b" in="b" dx="6" dy="0" result="b2"/>
    <feBlend in="r2" in2="g" mode="screen" result="rg"/>
    <feBlend in="rg" in2="b2" mode="screen"/>
  </filter>
</svg>
```
**Animate**: Decay `off-r` (`-12 -> 0`) and `off-b` (`+12 -> 0`) over `0.25 s` right after a beat hit!

## 3. Double-Stage Neon Bloom
```html
<filter id="neon-bloom" x="-30%" y="-30%" width="160%" height="160%">
  <feGaussianBlur in="SourceGraphic" stdDeviation="4" result="b1"/>
  <feGaussianBlur in="SourceGraphic" stdDeviation="16" result="b2"/>
  <feMerge>
    <feMergeNode in="b2"/>
    <feMergeNode in="b1"/>
    <feMergeNode in="SourceGraphic"/>
  </feMerge>
</filter>
```

## 4. Hand-Drawn Ink Wobble / Boil (2D Animation Look)
```html
<filter id="ink-boil" x="-10%" y="-10%" width="120%" height="120%">
  <feTurbulence id="boil-turb" type="fractalNoise" baseFrequency="0.03" numOctaves="3" seed="1" result="n"/>
  <feDisplacementMap in="SourceGraphic" in2="n" scale="5" xChannelSelector="R" yChannelSelector="G"/>
</filter>
```
**Animate**: Step `seed` at 8 fps (`Math.floor(t * 8)`) for authentic hand-drawn boiling ink outlines!

## 5. Water / Heat-Haze Refraction Ripple
```html
<filter id="ripple" x="-15%" y="-15%" width="130%" height="130%">
  <feTurbulence id="rip-t" type="turbulence" baseFrequency="0.015 0.045" numOctaves="2" seed="4" result="wave"/>
  <feDisplacementMap id="rip-d" in="SourceGraphic" in2="wave" scale="18" xChannelSelector="R" yChannelSelector="B"/>
</filter>
```
**Animate**: Modulate `baseFrequency` subtly (`0.015 + 0.004 * Math.sin(t * 2.5)`) and `scale` smoothly (`18 -> 0`) for a liquid entrance reveal.

## 6. Die-Cut White Sticker Outline (`feMorphology`)
```html
<filter id="sticker" x="-20%" y="-20%" width="140%" height="140%">
  <feMorphology in="SourceAlpha" operator="dilate" radius="8" result="thick"/>
  <feFlood flood-color="#ffffff" flood-opacity="1" result="white"/>
  <feComposite in="white" in2="thick" operator="in" result="outline"/>
  <feDropShadow in="outline" dx="0" dy="8" stdDeviation="8" flood-color="#000" flood-opacity="0.35" result="shadowed"/>
  <feMerge>
    <feMergeNode in="shadowed"/>
    <feMergeNode in="SourceGraphic"/>
  </feMerge>
</filter>
```
Perfect for talking-head cutouts, B-roll popups, and collage/Vox motion graphics!

## 7. Analog Film Grain Overlay
```html
<filter id="film-grain">
  <feTurbulence id="grain-t" type="fractalNoise" baseFrequency="0.75" numOctaves="2" seed="1"/>
  <feColorMatrix type="saturate" values="0"/>
</filter>
```
Place on a full-stage overlay with `opacity: 0.055; mix-blend-mode: overlay` and step `seed = Math.floor(t * 12)` for cinema grain.

## 8. Digital Glitch Horizontal Tear
```html
<filter id="glitch-tear" x="-10%" y="0%" width="120%" height="100%">
  <feTurbulence id="gl-t" type="turbulence" baseFrequency="0.001 0.18" numOctaves="1" seed="7" result="bands"/>
  <feDisplacementMap id="gl-d" in="SourceGraphic" in2="bands" scale="0" xChannelSelector="R" yChannelSelector="R"/>
</filter>
```
Pulse `gl-d` `scale` to `45` for `0.08 s` bursts on glitch beats, paired with `<audio src="sfx:glitch">`.
