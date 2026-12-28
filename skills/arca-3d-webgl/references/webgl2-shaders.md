# Headless Native WebGL2 & GLSL ES 3.00 Recipes

ArcaMotion executes real headless WebGL2 (`canvas.getContext('webgl2')`) natively via macOS CGL OpenGL Core and Linux EGL/GLESv3 (`pkg/raster/csrc/arca_webgl.c`) — zero Chromium, zero GPU driver headaches.

## 1. Fullscreen Fragment Shader Boilerplate (GLSL ES 3.00)

```js
const gl = canvas.getContext('webgl2', { alpha: true, premultipliedAlpha: false });
const vsSrc = `#version 300 es
in vec2 a_pos;
out vec2 v_uv;
void main() {
  v_uv = a_pos * 0.5 + 0.5;
  gl_Position = vec4(a_pos, 0.0, 1.0);
}`;

const fsSrc = `#version 300 es
precision highp float;
in vec2 v_uv;
uniform float u_time;
uniform vec2 u_res;
out vec4 fragColor;
void main() {
  vec2 uv = (gl_FragCoord.xy - 0.5 * u_res) / u_res.y;
  float r = length(uv);
  float glow = 0.08 / (abs(r - 0.32 - 0.04 * sin(u_time * 3.0 + atan(uv.y, uv.x) * 4.0)) + 0.015);
  vec3 col = vec3(0.15, 0.72, 0.98) * glow;
  fragColor = vec4(col, 1.0);
}`;
```

Always compile & link programs **once** at startup, then inside `window.film.seek(t)` simply set `gl.uniform1f(uTime, t); gl.drawArrays(gl.TRIANGLES, 0, 6);`!

---

## 2. Four Production Shader Archetypes

### A. Raymarched Chromatic Liquid Glass Orb
- Sphere / metaball SDF (`min(sdSphere(p - c1, r1), sdSphere(p - c2, r2))` with polynomial smooth-min `smin(a, b, 0.25)`).
- Compute surface normal `n` via tetrahedron finite differences (`eps = 0.001`).
- Sample environment gradient at three slightly offset refraction directions (`refract(rd, n, 1.0/1.42)`, `1.0/1.45`, `1.0/1.48`) for R, G, B -> instant physical chromatic dispersion + Fresnel rim `pow(1.0 - max(dot(n, -rd), 0.0), 4.0)`.

### B. 3D Procedural Earth / Globe (`threejs-earth` Equivalent in Zero Dependencies)
- Ray-sphere intersection (`b = dot(ro, rd); c = dot(ro, ro) - R*R; h = b*b - c`).
- Rotate hit normal around Y axis by `u_time * 0.35`.
- Drive procedural continents via 3D FBM simplex noise (`fbm(n * 3.2)`), ocean specular glint from directional sun light `L`, night-side city light clusters when `dot(n, L) < 0`, and bright Rayleigh atmosphere halo (`pow(1.0 - ndotv, 3.5) * vec3(0.25, 0.65, 1.0)`).

### C. Instanced 3D Tile Wall (`gl.drawArraysInstanced`)
- ArcaMotion natively supports `gl.vertexAttribDivisor` and `gl.drawArraysInstanced` — render 3,600+ spinning/rippling 3D tiles in `< 2 ms` per frame!
- Pass per-instance `(gridX, gridY, phase)` buffer once at init; compute perspective MVP + ripple Z displacement + lighting entirely in the vertex shader from `u_time`.

### D. Fisheye Lens & Barrel Distortion (`fisheye-motion`)
```glsl
vec2 fisheye(vec2 uv, float strength) {
  vec2 d = uv - 0.5;
  float r = length(d);
  float theta = atan(r, 0.5) * strength;
  return 0.5 + normalize(d + 1e-6) * tan(theta) * 0.5;
}
```
Modulate `strength` from `0.0 -> 1.15 -> 0.0` across high-energy transition beats.

---

## 3. WebGL2 Safety Checklist

1. **Always check shader logs**: If `gl.getShaderParameter(sh, gl.COMPILE_STATUS)` is false, throw `new Error(gl.getShaderInfoLog(sh))` so `arcamotion check` catches GLSL typos immediately!
2. **Match canvas backing resolution**: Set `<canvas width="1920" height="1080">` (or `960×540` scaled smoothly if ultra-heavy raymarching needs 2× speed on software EGL).
3. **Clear alpha cleanly**: `gl.clearColor(0, 0, 0, 0); gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);` when compositing WebGL2 over HTML backgrounds.
