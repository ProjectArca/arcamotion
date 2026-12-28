# Vector Presenter Rig & Multi-Character Casting Guide

A production-ready reference for building **expressive, deterministic SVG human presenters & mixed-gender casts** in ArcaMotion — zero external rigging tools, 100% crisp at 1080p and 4K, and fully compatible with ArcaMotion's native SVG subset (`<ellipse>`, `<circle>`, `<rect>`, `<path>`, `<line>`, `<polygon>`).

---

## 1. Cast Anatomy & Character Archetypes

Build every character inside a self-contained `<g id="char-..." style="transform-origin: cx cy;">` with cleanly separated semantic sub-groups (`#torso`, `#arm-l`, `#arm-r`, `#head`, `#eyes`, `#mouth`, `#hair`) so each part animates independently:

### A. Female Presenter Rig (e.g., *Nara*)
- **Silhouette cues**: Soft oval face (`<ellipse rx="74" ry="84"/>`), warm blush cheeks (`<ellipse rx="13" ry="8" fill="#fca5a5" opacity="0.55"/>`), back hair drape behind head + styled front bangs/bob (`<path>`), blazer/collar neckline (`#0f766e` teal or `#4f46e5` indigo), subtle ear studs (`<circle>`).
- **Palette contrast**: Keep outfit hue distinct from background board so the presenter pops cleanly at phone thumbnail size.

### B. Male Presenter Rig (e.g., *Raka*)
- **Silhouette cues**: Slightly broader shoulders (`<path>` hoodie/shirt collar), structured jaw/face (`<ellipse rx="78" ry="82"/>`), short textured/spiky hair crown (`<path>`), optional rectangular glasses (`<rect rx="7"/>`), distinct accent jacket (`#2563eb` cobalt or `#1e293b` slate).

### C. Mixed Duo (`duo-mixed`) & Ensemble Mix (`ensemble-mix`)
- **Visual distinction rule**: Give each character a **unique primary outfit color + unique hair silhouette + unique speech-bubble tint** (e.g., Character A = teal blazer + warm yellow bubble on left; Character B = cobalt hoodie + cyan bubble on right; Character C = coral sweater + white bubble).
- **Active speaker emphasis**: While Character A speaks, gently lift A (`scale(1.04)`) and keep A's lip-sync active while Character B holds a listening posture (subtle blink + gentle attentive nod `rotate(±1.5deg)`).

---

## 2. Six Deterministic Gesture Poses Per Beat

Animate arms cleanly by interpolating shoulder rotation & hand coordinates between named poses inside `window.film.seek(t)`:

| Pose ID | Left Arm / Right Arm | Narrative Moment |
|---|---|---|
| **`wave`** | Right hand raised high oscillating `rotate(-18° ± 14° * sin(t*12))` | Intro greeting (`0.0 – 2.5 s`) |
| **`point-to-board`** | Board-side arm extended straight toward explainer card/metric | Explaining a diagram, stat, or live UI (`Beat 2–4`) |
| **`present-open`** | Both hands open outward at chest height (`±18°` gentle rhythm) | Thesis statement, introducing a concept |
| **`thinking`** | One hand raised near chin, head tilted `rotate(-5deg)` | Problem / question / curiosity gap beat |
| **`compare`** | Left hand up (`-14px`) / right hand down (`+14px`) alternating gently | "Old Way vs New Way" or benchmark comparison |
| **`celebrate`** | Both arms raised high `V`-shape + vertical bounce `abs(sin(t*6.5)) * 16px` | Payoff, breakthrough climax, final CTA |

---

## 3. Deterministic Blink, Lip-Sync & Head Bob

Never animate mouths or eyes with `Math.random()`. Use pure deterministic functions of time `t`:

```js
// 1. Natural Blink every ~3.6 seconds (quick 140ms shut)
function evalBlink(t, phaseOffset = 0) {
  const cyc = (t + phaseOffset) % 3.6;
  return (cyc > 3.42 && cyc < 3.56) ? 0.12 : 1.0; // scaleY on eye group
}

// 2. Caption/VO-Synced Lip-Sync (only moves while speaking!)
function evalMouthOpen(t, activeSpeaking) {
  if (!activeSpeaking) return 0.0; // closed happy smile on silent holds
  const syll = Math.abs(Math.sin(t * 15.5) * Math.cos(t * 6.2));
  return 0.25 + 0.75 * syll; // 0..1 vertical mouth opening
}

// 3. Subtle Living Head Bob & Tilt
function evalHeadPose(t, activeSpeaking) {
  const bobY = activeSpeaking ? Math.sin(t * 5.2) * 3.5 : Math.sin(t * 1.8) * 1.5;
  const tilt = activeSpeaking ? Math.sin(t * 2.6) * 2.4 : Math.sin(t * 1.1) * 1.0;
  return { bobY, tilt };
}
```

Apply cleanly inside `window.film.seek(t)`:
```js
eyesEl.style.transform = `scaleY(${evalBlink(t).toFixed(3)})`;
const open = evalMouthOpen(t, isSpeakingNow);
mouthEl.setAttribute('ry', (4 + open * 13).toFixed(1)); // crisp SVG <ellipse> mouth!
const hp = evalHeadPose(t, isSpeakingNow);
headEl.style.transform = `translateY(${hp.bobY.toFixed(1)}px) rotate(${hp.tilt.toFixed(2)}deg)`;
```

---

## 4. Presenter-vs-Board Framing Splits

| Aspect | Solo Presenter Layout | Mixed Duo (`duo-mixed`) Layout |
|---|---|---|
| **`16:9` (`1920×1080`)** | Presenter anchored left third (`x: 80..620`, bottom-aligned); explainer whiteboard/cards occupy right two-thirds (`x: 680..1820`) | Character A at `x: 90..540`, Character B at `x: 1380..1830`, shared topic card / comparison chart centered at `x: 580..1340` |
| **`9:16` (`1080×1920`)** | Explainer board in upper focal box (`y: 280..860`); presenter waist-up below board (`y: 780..1190`); captions safely at `y: 1235..1440` | Character A & B side-by-side in lower half (`y: 760..1180`) with alternating color-coded speech bubbles in `y: 310..730` |

---

## 5. Minimal Copy-Paste Female/Male SVG Head Template

```html
<svg width="360" height="420" viewBox="0 0 360 420">
  <!-- Torso -->
  <path d="M 60 420 C 66 300, 118 265, 180 265 C 242 265, 294 300, 300 420 Z"
        fill="#0f766e" stroke="#111" stroke-width="5"/>
  <!-- Neck -->
  <rect x="156" y="226" width="48" height="52" rx="18" fill="#f3c6a5" stroke="#111" stroke-width="4"/>
  <!-- Head Group (animated with head bob/tilt) -->
  <g id="head" style="transform-origin:180px 168px;">
    <!-- Back hair (omit for short-haired male presenter) -->
    <path d="M 96 155 C 92 64, 268 64, 264 155 L 274 268 C 235 280, 125 280, 86 268 Z"
          fill="#1e1b4b" stroke="#111" stroke-width="5"/>
    <!-- Ears (<ellipse> natively supported!) -->
    <ellipse cx="106" cy="170" rx="14" ry="20" fill="#f3c6a5" stroke="#111" stroke-width="4"/>
    <ellipse cx="254" cy="170" rx="14" ry="20" fill="#f3c6a5" stroke="#111" stroke-width="4"/>
    <!-- Face oval (<ellipse> fill + stroke!) -->
    <ellipse cx="180" cy="166" rx="74" ry="84" fill="#f3c6a5" stroke="#111" stroke-width="5"/>
    <!-- Warm blush cheeks -->
    <ellipse cx="136" cy="186" rx="14" ry="8" fill="#fca5a5" opacity="0.6"/>
    <ellipse cx="224" cy="186" rx="14" ry="8" fill="#fca5a5" opacity="0.6"/>
    <!-- Front bangs -->
    <path d="M 106 144 C 118 82, 242 82, 254 144 C 218 118, 146 118, 106 144 Z"
          fill="#1e1b4b" stroke="#111" stroke-width="4"/>
    <!-- Eyes group (scaleY for blink) -->
    <g id="eyes" style="transform-origin:180px 162px;">
      <circle cx="152" cy="162" r="9" fill="#111"/>
      <circle cx="208" cy="162" r="9" fill="#111"/>
      <circle cx="155" cy="159" r="3" fill="#fff"/>
      <circle cx="211" cy="159" r="3" fill="#fff"/>
    </g>
    <!-- Animated mouth (<ellipse> ry modulated by lip-sync!) -->
    <ellipse id="mouth" cx="180" cy="208" rx="18" ry="6" fill="#be123c" stroke="#111" stroke-width="4"/>
  </g>
</svg>
```

> **Engine Guarantees (v0.3.1+):** `<ellipse>` fill & stroke render natively (CR-17), setting `opacity: 0` on a scene container hides all descendants including `position: absolute` badges (CR-18), and elements from `<template>.content.firstElementChild` keep a live `.style` before and after `appendChild` without re-querying (CR-19).
