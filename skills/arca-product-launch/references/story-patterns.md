# Launch Film Story Patterns

Proven multi-act blueprints for repository launches, developer tools, SaaS announcements, and flagship brand reveal films in ArcaMotion.

## Pattern A: Open-Source / Repo Launch (25 – 35 s)

Best for GitHub releases, CLI tools, compilers, SDKs, and libraries.

| Act | Time | Visual Beat | Motion / Camera | SFX Cue |
|-----|------|-------------|-----------------|---------|
| **1. Friction** | 0 – 4 s | Old painful stack (e.g. `420 MB Chromium`, `18s cold start`, brittle YAML) stacked in muted red/slate pills | Subtle claustrophobic push-in (`1.00 -> 1.04`) | Low ambient `sfx:pad` |
| **2. Pivot** | 4 – 6 s | Single bold thesis line wipes across (`"One native binary."`) | Hard clip-path reveal + contrast flip | `sfx:whoosh` + `sfx:impact` |
| **3. Terminal Proof** | 6 – 14 s | Live typed CLI command + real instant stdout lines appearing staggered | Smooth `1.12x` dolly toward stdout success badge | `sfx:typewriter` + `sfx:chime` |
| **4. Architecture / Capability** | 14 – 22 s | 3 modular cards or live SVG/WebGL2/Canvas demo proving real capability | Staggered `0.12s` spring cards + subtle 3D tilt | `sfx:pop` × 3 |
| **5. Benchmark Strip** | 22 – 27 s | Real side-by-side horizontal bars with verified numbers (`tabular-nums`) | Synchronized bar wipe (`easeOutExpo`) | `sfx:shimmer` |
| **6. Repo Lockup** | 27 – 30 s | Logo SVG + `github.com/org/repo` + install one-liner pill | Clean settle + 2.5 s hold | `sfx:subdrop` |

---

## Pattern B: SaaS / Desktop Product Launch (30 – 45 s)

Best for visual apps, studios, dashboards, and AI workspaces.

1. **0 – 5 s (Hook Question / Contrast)**: One crisp editorial headline (`72–96px`), generous negative space.
2. **5 – 14 s (Hero Workspace Reveal)**: Full framed app window tilts from `rotateX(14deg) scale(0.92)` into flat `0deg scale(1.0)` over a soft radial glow.
3. **14 – 24 s (Macro Feature Tour)**: Two continuous camera zooms (`1.5x`) into specific panels — e.g. command palette -> live output preview — with animated cursor and highlight ring.
4. **24 – 34 s (Workflow Montage)**: 3 quick cards (1.8 s each) showing integrations, speed, or export targets.
5. **34 – 40 s (Brand Resolve)**: App recedes with soft blur, logo mark + tagline + domain CTA settles cleanly.

---

## Pattern C: Brand / Flagship Film ("Star" Launch, 45 – 60 s)

Best for major v1.0 milestones or flagship identity films (combining HTML typography, SVG filters, CSS 3D, and WebGL2 shaders).

- **Act I — Atmosphere (0 – 10 s)**: Pure dark stage, WebGL2 procedural shader or caustic light field, single poetic manifesto line.
- **Act II — Tension & Craft (10 – 25 s)**: Editorial ink-press or liquid-glass typography reveals, SVG `<filter>` morphs, macro geometric wireframes.
- **Act III — Proof Wall (25 – 42 s)**: High-density showcase (3D ring of feature cards, instanced WebGL2 tile wall, real benchmarks).
- **Act IV — Resolution (42 – 55 s)**: All energy pulls inward to the center mark; 20:50:30 logo animation -> brand wordmark -> final URL hold.

## Modular Scene Harness (Drop-In JS Pattern)

Keep long launch films maintainable by separating each act into a pure `render(localT, dur)` function:
```js
const ACTS = [
  { id: 'act1', start: 0,  end: 5,  render: renderFriction },
  { id: 'act2', start: 5,  end: 14, render: renderTerminal },
  { id: 'act3', start: 14, end: 23, render: renderProof },
  { id: 'act4', start: 23, end: 30, render: renderLockup },
];

window.film = {
  duration: 30,
  seek(t) {
    for (const act of ACTS) {
      const el = document.getElementById(act.id);
      const active = t >= act.start && t < act.end;
      el.style.display = active ? 'flex' : 'none';
      if (active) act.render(t - act.start, act.end - act.start, el);
    }
  }
};
window.film.seek(0);
```
