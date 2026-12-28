---
name: arca-3d-webgl
description: Build 3D CSS perspective illusions, instanced WebGL2 GLSL ES 3.00 shaders, liquid glass refraction, 3,600-tile 3D walls, dolly-zoom perspective loops, 3D particle fields, and fisheye lens effects natively in ArcaMotion without Chromium. Consolidated from perspective-illusion, threejs-earth-render, 3d-chladni-render, remotion-3d-ticker, and fisheye-motion.
---

# ArcaMotion — CSS 3D, WebGL2 Shaders & Optical Illusions

ArcaMotion ships **two native 3D pipelines** with zero Chromium:
1. **CSS 3D Projective Layers** (`perspective`, `perspective-origin`, `transform-style: preserve-3d`, `backface-visibility`, `rotateX/Y/Z`, `translate3d`, `translateZ`) with automatic back-to-front depth sorting.
2. **Native Headless WebGL2 (`GLSL ES 3.00`)** via macOS CGL OpenGL Core and Linux surfaceless EGL/GLESv3 (GPU or Mesa `llvmpipe`).

## 1. CSS 3D Techniques (Cards, Tickers & Orbit Rings)
- Set `perspective: 1600px` on the stage container and `transform-style: preserve-3d` on the orbiting wrapper.
- Position each card in 3D space using `translate3d(x, y, z) rotateY(deg) scale(s)`.
- **Infinite 3D Vertical Ticker**: stack card columns along Y with wrapped modulo offsets and tilt the wall with `rotateX(12deg) rotateY(-18deg)`.
- **3D Flip / Flap Board**: pair `.top` (`transform-origin: 50% 100%`) and `.bot` (`transform-origin: 50% 0%`) halves with `backface-visibility: hidden` and `clip-path: inset(...)`.

## 2. Native Headless WebGL2 (`#version 300 es`)
Request a WebGL2 context on any `<canvas>`:
```js
const gl = canvas.getContext('webgl2', { alpha: true, preserveDrawingBuffer: true });
```
Supported natively across macOS & Linux:
- Full GLSL ES 3.00 vertex + fragment shaders (`#version 300 es`, uniforms, `mat4`, `sampler2D`, `R8`, `RGBA`, mipmaps, `fwidth`).
- Hardware instancing (`gl.vertexAttribDivisor`, `gl.drawArraysInstanced`, `gl.drawElementsInstanced`) — effortlessly renders 3,600+ textured 3D tiles at interactive speeds.
- Texture sources: load `<img>` assets (PNG/JPG/WebP) OR live offscreen 2D `<canvas>` masks directly into `gl.texImage2D(...)`.

## 3. Signature 3D Visual Recipes
- **Dolly-Zoom Perspective Illusion**: keep framing width `W` constant at focus depth `zf` while sweeping horizontal `fov` logarithmically from telephoto (`2°`, flat orthographic feel) to wide (`45°–75°`, deep 3D corridor); swap object Z-positions during the flat telephoto hold.
- **Liquid Glass Refraction**: displace a subdivided hemisphere mesh with animated multi-frequency trig waves, sample background/text `sampler2D` along 7 chromatic dispersion `refract()` rays, and blend Fresnel specular highlights.
- **3D Chladni / Cymatic Particle Fields**: compute nodal standing-wave surfaces `cos(n*PI*x)*cos(m*PI*y) - cos(m*PI*x)*cos(n*PI*y) = 0` in vertex shaders or instanced point quads, optionally driven by `window.__arca_audio_peaks`.
- **Fisheye & Screen-Photo Focus**: render UI/image texture through a fragment shader applying radial barrel distortion `r' = r * (1 + k1*r^2 + k2*r^4)`, subtle RGB subpixel moiré, vignette, and animated highlight focus.

## Verify WebGL2 Environment & Output
```sh
arcamotion doctor                                         # verify webgl2 backend
arcamotion snapshot scene3d.html --at 0,1.5,3 -o /tmp/3d  # inspect 3D stills
arcamotion render scene3d.html -f 60 -q high -o scene3d.mp4
```

## Deep References

- [references/css3d-and-perspective.md](references/css3d-and-perspective.md) — CSS 3D carousels (`preserve-3d` depth sorting), flip cards, isometric exploded stacks, dolly-zoom perspective illusions, 3D cylindrical tickers, and Keynote device tilts.
- [references/webgl2-shaders.md](references/webgl2-shaders.md) — GLSL ES 3.00 boilerplate and 4 native headless WebGL2 shader archetypes (chromatic liquid glass refraction, 3D procedural globe, instanced 3,600-tile wall, and fisheye lens distortion).
