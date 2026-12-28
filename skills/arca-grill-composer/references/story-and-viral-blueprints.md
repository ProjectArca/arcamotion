# Story Structures & Viral Blueprints (Exact Beat Timing)

Scale every beat automatically to the user's chosen `Length` (`T` seconds). Below are exact percentage splits and concrete `45 s` timings.

---

## 1. Dan Harmon's Story Circle (`story-circle`) — 8 Beats

The gold-standard narrative loop for `30–60 s` short reels and explainers:

| Beat | Story Circle Step | Share of `T` | `45 s` Window | Narrative Job & Visual Move |
|---|---|---|---|---|
| **1. YOU** | Zone of comfort + **Hook** | `0% – 10%` | `0.0 – 4.5 s` | Establish relatable status quo via chosen Hook (`fake-ui`, `stat-shock`, etc.) |
| **2. NEED** | Something isn't right | `10% – 22%` | `4.5 – 10.0 s` | Surface the friction / itch — visual tension rises (`red` accent / error alert) |
| **3. GO** | Enter unfamiliar situation | `22% – 34%` | `10.0 – 15.5 s` | Protagonist/viewer makes the leap (`whoosh` camera shift into new visual world) |
| **4. SEARCH** | Adapt, experiment, trials | `34% – 50%` | `15.5 – 22.5 s` | Fast montage of 2–3 attempts / comparisons / data discoveries |
| **5. FIND** | Get what they wanted | `50% – 64%` | `22.5 – 29.0 s` | The "Aha!" breakthrough centerpiece — bold visual reveal + `impact` / `chime` |
| **6. TAKE** | Pay the price / catch / proof | `64% – 76%` | `29.0 – 34.5 s` | Honest tradeoff, hard benchmark proof, or surprising twist that earns trust |
| **7. RETURN** | Bring it back to familiar world | `76% – 88%` | `34.5 – 39.5 s` | Show the original `fake-ui` or starting workflow now transformed effortlessly |
| **8. CHANGE** | New normal + CTA / Loop | `88% – 100%` | `39.5 – 45.0 s` | Crisp final takeaway + CTA lockup (or seamless sentence bridge back to `0.0 s`) |

---

## 2. Three-Act Classic (`three-act`)
- **Act I — Setup (`0% – 25%`)**: Hook -> Context -> Inciting Question.
- **Act II — Escalation (`25% – 75%`)**: Complication -> Turning Point -> Proof Demo / Climax.
- **Act III — Resolution (`75% – 100%`)**: Payoff -> Memorable One-Liner -> CTA Hold.

## 3. Pixar Story Spine (`pixar-spine`)
1. `0–12%` Once upon a time / Every day... (Status quo)
2. `12–26%` Until one day... (Disruption hook)
3. `26–44%` Because of that... (First consequence)
4. `44–64%` Because of that... (Escalation)
5. `64–84%` Until finally... (Breakthrough climax)
6. `84–100%` And ever since then... (New reality + CTA)

## 4. Kishōtenketsu (`kishotenketsu`) — Twist Without Conflict
- **Ki (`0–22%`)**: Introduce subject cleanly.
- **Shō (`22–50%`)**: Deepen pattern so viewer thinks they know where it's going.
- **Ten (`50–78%`)**: Unexpected visual/conceptual pivot (color inversion / scale zoom-out).
- **Ketsu (`78–100%`)**: Snap both halves together into one unforgettable insight.

## 5. Problem -> Agitate -> Solve (`problem-agitate-solve`)
- **Problem (`0–20%`)**: Name the exact pain in 1 punchy beat.
- **Agitate (`20–45%`)**: Quantify the wasted hours, bloated MBs, or missed opportunities.
- **Solve (`45–82%`)**: Live visual demonstration + real proof numbers.
- **CTA (`82–100%`)**: Single clear next action.

## 6. Myth vs Reality (`myth-vs-reality`)
- Repeat 3 rapid pairs (`Myth` crossed out in red -> `Reality` stamped in bold accent), escalating from obvious to mind-blowing, ending with a unified synthesis frame.

---

## 7. Script Formatting Template (For `auto-after-script` Mode)

When running in `auto-after-script`, output the script in this compact, reviewable table so the user can approve in 10 seconds:

```markdown
### Locked Production Spec
- Format: `short-reel` | Aspect: `9:16 (1080×1920)` | Length: `45s` | Run mode: `auto-after-script`
- Visual: `comic-ink` | Edit: `comic-panel-slam` | FX: `comic-halftone-pop` + `speedlines`
- Hook: `fake-ui` | Viral: `hook-retain-reward` | Story: `story-circle` | Captions: `kinetic-type`

| Time | Beat | Visual Action | Caption / VO (≤ 14 words) | SFX |
|---|---|---|---|---|
| 0.0–4.5s | 1. YOU (Fake UI Hook) | iOS notification pops on comic panel: "Render failed: Out of RAM" | "Your laptop fan sounds like a jet engine again." | `sfx:pop`, `sfx:glitch` |
| ... | ... | ... | ... | ... |
```
