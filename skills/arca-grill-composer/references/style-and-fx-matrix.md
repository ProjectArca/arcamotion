# Smart `Arca chooses` Pairing Matrix & Style Recipes

Whenever the user leaves a dimension as **`Arca chooses`** (or any agent-chooses marker like `Juno chooses`), resolve it using this curated synergy table so every layer amplifies the same creative intent.

## 1. Visual Style -> Default Auto-Choice Synergy Matrix

| Chosen `visual-style` | Auto `edit-style` | Auto `fx-preset` | Auto `extra-effects` | Auto `captions` | Default SFX Palette |
|---|---|---|---|---|---|
| **`comic-ink`** | `comic-panel-slam` | `comic-halftone-pop` | `speedlines` + `camera-shake-micro` | `kinetic-type` (or `comic-bubble`) | `impact`, `swoosh`, `pop`, `click` |
| **`vox-editorial`** | `documentary-calm` | `analog-cinema-grain` | `progress-bar-rail` | `vox-highlighted` | `swoosh`, `click`, `pad` |
| **`kurzgesagt-flat`** | `one-take-camera` | `clean-studio` | `spotlight-sweep` | `karaoke-pill` | `pop`, `whoosh`, `chime` |
| **`keynote-glass`** | `beat-locked-hype` | `liquid-glass-goo` | `3d-card-tilt` + `lens-flash-hits` | `minimal-subtitle` | `riser`, `subdrop`, `shimmer` |
| **`swiss-ink-press`** | `documentary-calm` | `analog-cinema-grain` | `floating-hud-telemetry` | `typewriter-mono` | `typewriter`, `click`, `swoosh` |
| **`3b1b-blackboard`** | `one-take-camera` | `clean-studio` | `floating-hud-telemetry` | `minimal-subtitle` | `pad`, `chime`, `pop` |
| **`blueprint-cad`** | `split-screen-tempo` | `clean-studio` | `floating-hud-telemetry` | `typewriter-mono` | `click`, `swoosh`, `shimmer` |
| **`risograph-zine`** | `fast-jump-cut` | `paper-boil-2d` | `sticker-cutout-border` | `hormozi-bold` | `pop`, `impact`, `whoosh` |
| **`retro-crt`** | `fast-jump-cut` | `vhs-crt-scanline` | `audio-reactive-eq` | `typewriter-mono` | `glitch`, `typewriter`, `subdrop` |
| **`cyber-neon`** | `beat-locked-hype` | `cyber-glitch-rgb` | `lens-flash-hits` + `audio-reactive-eq` | `kinetic-type` | `riser`, `impact`, `glitch`, `subdrop` |
| **`paper-collage`** | `comic-panel-slam` | `paper-boil-2d` | `sticker-cutout-border` | `hormozi-bold` | `swoosh`, `pop`, `click` |
| **`minimal-mono`** | `whip-pan-kinetic` | `clean-studio` | `progress-bar-rail` | `kinetic-type` | `impact`, `click`, `subdrop` |

## 2. Format -> Auto Viral Framework & Story Structure Matrix

| Chosen `format` | Auto `viral-framework` | Auto `story-structure` | Auto `hook-formulas` |
|---|---|---|---|
| `short-reel` | `hook-retain-reward` | `story-circle` | `fake-ui` (or `bold-contrarian`) |
| `youtube-explainer` | `curiosity-loop` | `three-act` | `visual-metaphor` |
| `product-launch` | `proof-first` | `problem-agitate-solve` | `broken-demo` |
| `social-ad` | `pas` | `problem-agitate-solve` | `stat-shock` |
| `podcast-clip` | `contrarian-flip` | `myth-vs-reality` | `text-behind-subject` |
| `data-story` | `proof-first` | `chronological-journey` | `stat-shock` |
| `brand-film` | `bab-before-after-bridge` | `heros-journey-mini` | `visual-metaphor` |
| `lyric-manifesto` | `curiosity-loop` | `kishotenketsu` | `bold-contrarian` |

---

## 3. Signature `comic-ink` Production Recipe (ArcaMotion-Native)

Drop these CSS primitives straight into any `comic-ink` composition (0 unsupported properties, 100% crisp on macOS & Linux):

```css
/* Warm comic newsprint + subtle halftone Ben-Day dot texture */
.comic-stage {
  background-color: #fbf5e6;
  background-image: radial-gradient(rgba(17, 17, 17, 0.14) 2px, transparent 2.2px);
  background-size: 16px 16px;
}

/* Signature thick-ink comic panel with hard zero-blur offset shadow */
.comic-panel {
  background: #ffffff;
  border: 6px solid #111111;
  border-radius: 8px;
  box-shadow: 12px 12px 0px #111111;
}

/* Speech bubble / caption box */
.comic-caption-box {
  background: #ffd60a;
  color: #111111;
  border: 5px solid #111111;
  box-shadow: 8px 8px 0px #111111;
  font-weight: 900;
  text-transform: uppercase;
  letter-spacing: -0.02em;
}
```

### Radial Manga Speedlines (Canvas 2D — Fast & Deterministic)
```js
function drawSpeedlines(ctx, cx, cy, W, H, t, color = 'rgba(17,17,17,0.16)') {
  ctx.save();
  ctx.strokeStyle = color;
  const rays = 48;
  const phase = Math.floor(t * 12) * 0.17; // 12fps comic kinetic step!
  for (let i = 0; i < rays; i++) {
    const a = (i / rays) * Math.PI * 2 + phase;
    const r0 = 260 + ((i * 37) % 140);
    const r1 = Math.max(W, H);
    ctx.lineWidth = (i % 3 === 0) ? 5 : 2;
    ctx.beginPath();
    ctx.moveTo(cx + Math.cos(a) * r0, cy + Math.sin(a) * r0);
    ctx.lineTo(cx + Math.cos(a) * r1, cy + Math.sin(a) * r1);
    ctx.stroke();
  }
  ctx.restore();
}
```

### Micro Camera Shake on Comic Slam (`camera-shake-micro`)
```js
function microShake(t, hitTimes) {
  let dx = 0, dy = 0;
  for (const h of hitTimes) {
    const dt = t - h;
    if (dt >= 0 && dt < 0.22) {
      const mag = Math.exp(-dt * 22) * 14;
      dx += Math.sin(dt * 190) * mag;
      dy += Math.cos(dt * 155) * mag * 0.7;
    }
  }
  return { dx, dy };
}
```
