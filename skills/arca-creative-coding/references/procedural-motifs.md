# Procedural Creative-Coding Motifs (Deterministic Canvas 2D)

Every motif below is **100% pure-function deterministic** (`frame(t)` depends solely on `t` + fixed seeded PRNG — never `Math.random()` or accumulated `dt` drift!), so ArcaMotion's parallel chunk workers render bit-identical seamless loops across all CPU cores.

## 0. Mandatory Seeded PRNG (Use Instead of `Math.random()`)
```js
function mulberry32(seed) {
  let a = seed >>> 0;
  return function() {
    a |= 0; a = (a + 0x6D2B79F5) | 0;
    let t = Math.imul(a ^ (a >>> 15), 1 | a);
    t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
    return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
  };
}
```

---

## 1. Volumetric Stage Spotlight & Dust Motes (`light-spotlight`)
- Paint deep dark stage (`#06070c`), draw a sweeping volumetric cone via `ctx.createLinearGradient` + `globalCompositeOperation = 'lighter'` polygon beam whose apex angle oscillates as `Math.sin(t * 0.9) * 0.28`.
- Scatter 140 pre-seeded dust motes; compute each mote's `(x, y)` analytically from `(x0 + vx * t) % W`, glowing brightly only when its signed distance falls inside the active spotlight cone.

## 2. Spinning Vinyl Turntable & Tonearm (`vinyl-player`)
- Draw dark platter + concentric micro-grooves (`for r = 140..360 step 4` low-alpha strokes) + rotating center album label (`angle = t * Math.PI * 2 * (33.33 / 60)`).
- Overlay a fixed diagonal specular light sheen (`globalCompositeOperation = 'screen'`) that does NOT rotate — the contrast between fixed sheen and spinning grooves sells physical realism.
- Animate the metallic tonearm swinging from rest (`-24°`) onto the outer groove (`-8°`) during `t = 0..1.2 s`, then imperceptibly tracking inward.

## 3. Printed Fabric Curtain / Wave Cloth (`printed-curtain`)
- Render vertical strips (`x = 0..W step 4`) where each column samples a traveling multi-harmonic sine wave `z(x, y, t) = sin(x*0.012 - t*2.4) + 0.45*sin(x*0.029 + y*0.004 - t*1.6)`.
- Modulate both vertical displacement (`dy = z * 18`) and Lambertian shading (`shade = 0.72 + 0.28 * dz_dx`) to turn flat stripes or poster graphics into tactile billowing fabric.

## 4. Procedural Swimming Koi / Spine Fish (`procedural-fish`)
- Represent each fish as a parametric spine of `N = 12` joints along a smooth figure-eight / Lissajous path `(cx(t), cy(t))`.
- Evaluate spine positions analytically at `t - j * 0.045` for joint `j = 0..N-1`, offset each joint perpendicularly by a tapered body-width profile `width[j]`, and connect left/right contours with `quadraticCurveTo`.
- Add subtle trailing ripple rings (`ctx.arc`) spawned at fixed deterministic intervals.

## 5. Audio-Reactive Spectrum & Waveform (`__arca_audio_peaks`)
ArcaMotion exposes `window.__arca_audio_peaks(src, buckets)` returning normalized `0..1` peak amplitudes across an `<audio>` track:
```js
const peaks = window.__arca_audio_peaks("music.wav", 180) || [];
const duration = 6;
window.film = {
  duration,
  seek(t) {
    const idx = Math.max(0, Math.min(peaks.length - 1, Math.floor((t / duration) * peaks.length)));
    const energy = peaks[idx] ?? (0.35 + 0.35 * Math.abs(Math.sin(t * 4)));
    // Drive radial ring scale, bar equalizer heights, or shader glow smoothly from energy
  }
};
```

## 6. Interactive CLI / AI Streaming Typer (`claude-typer`)
- Pre-define prompt + response blocks with exact character timestamps (`{ t0, rateCharsPerSec, text, role }`).
- Compute visible slice purely from `t`, auto-scroll container smoothly when line count exceeds viewport height, and pulse a subtle spinner glyph (`⠋⠙⠹⠸⠼⠴⠦⠧⠇⠏` indexed by `Math.floor(t * 12) % 10`) during "thinking" beats.

## 7. Chladni Acoustic Standing-Wave Patterns (2D Canvas / WebGL2)
- Evaluate `f(x, y) = cos(n * π * x) * cos(m * π * y) - cos(m * π * x) * cos(n * π * y)` over normalized `[-1, 1]²`.
- Morph mode numbers `(n, m)` smoothly across beats (`(3,5) -> (4,7) -> (2,6)`); draw glowing sand particles concentrated wherever `|f(x, y)| < 0.06` for mesmerizing geometric resonance art.
