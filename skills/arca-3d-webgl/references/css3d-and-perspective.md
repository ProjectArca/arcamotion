# CSS 3D Transforms, Perspective Illusions & Depth Sorting

ArcaMotion includes a native projective 3D homography rasterizer (`pkg/raster/csrc/arca_3d.c`) supporting `perspective`, `transform-style: preserve-3d`, `rotateX/Y/Z`, `translate3d`, `backface-visibility: hidden`, and painter's depth sorting across sibling layers.

## 1. 3D Carousel / Ring of Cards (`preserve-3d`)
```html
<div id="rig" style="position:absolute;left:960px;top:540px;perspective:1200px;transform-style:preserve-3d;">
  <div id="ring" style="transform-style:preserve-3d;">
    <!-- 8 cards placed at radius R = 520px -->
  </div>
</div>
```
```js
const N = 8, R = 520;
// Place each card i at angle = (i / N) * 360:
// card.style.transform = `translate(-50%, -50%) rotateY(${angle}deg) translateZ(${R}px)`;
// Then inside window.film.seek(t):
ring.style.transform = `rotateX(-8deg) rotateY(${(t * 45).toFixed(2)}deg)`;
```
ArcaMotion automatically depth-sorts child cards along view-space `Z` so front cards cleanly occlude rear cards.

## 2. True Flip Card (`backface-visibility: hidden`)
Place `.front` (`rotateY(0deg)`) and `.back` (`rotateY(180deg)`) inside a `.card-3d` with `transform-style: preserve-3d`. Both faces have `backface-visibility: hidden`. Rotating `.card-3d` from `rotateY(0deg)` to `rotateY(180deg)` smoothly flips without Z-fighting.

## 3. Isometric Product / Architecture Stack
Stack UI layers (database -> API -> UI -> cursor) in clean isometric elevation:
```css
.iso-stack {
  transform-style: preserve-3d;
  transform: perspective(1400px) rotateX(56deg) rotateZ(-42deg);
}
```
Animate each layer's `translateZ(0px -> i * 75px)` with staggered `easeOutExpo` to explode a flat architecture diagram into a 3D exploded blueprint.

## 4. Dolly-Zoom / Vertigo Perspective Illusion (`perspective-illusion`)
Keep the foreground subject the **same visual size** while warping background spatial depth dramatically:
- Simultaneously shrink `perspective` from `2400px` down to `420px` while scaling `translateZ` proportionally so the focal plane stays locked at `1.0×` scale and background planes rush away/toward the viewer.

## 5. 3D Cylindrical Ticker / Ribbon (`3d-ticker`)
Arrange 16 narrow text slices around a vertical cylinder (`rotateY(i * 22.5deg) translateZ(380px)`) and spin `ring.style.transform = rotateY(-t * 50deg)` for a broadcast stock/news ribbon wrapping around a hero object.

## 6. Hero Product Device Tilt (Keynote Stage)
Tilt a framed app mockup gently in 3D space without breaking sharpness:
```js
const rx = 14 * (1 - easeOutExpo(p)) + Math.sin(t * 0.8) * 1.5;
const ry = -18 * (1 - easeOutExpo(p)) + Math.cos(t * 0.6) * 2.5;
mockup.style.transform = `perspective(1400px) rotateX(${rx.toFixed(2)}deg) rotateY(${ry.toFixed(2)}deg)`;
```
Keep angles moderate (`|rx|, |ry| <= 24°`) when text inside the mockup must stay crisp and legible.
