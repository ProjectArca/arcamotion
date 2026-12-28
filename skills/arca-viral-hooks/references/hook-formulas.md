# 10 Scroll-Stopper Hook Formulas (`0.0 – 3.0 s`)

Every hook below follows the **Visual + Text + Sound** triad so the reel grabs attention even on muted autoplay AND hits harder with sound on.

| # | Formula ID | `0.0 – 1.0 s` Visual Trigger | `1.0 – 3.0 s` Escalation | SFX Cue |
|---|---|---|---|---|
| 1 | **`fake-ui`** | Notification / chat bubble / OS alert pops immediately in focal zone | 2nd reply or cursor click shatters UI into Scene 2 | `sfx:pop` + `sfx:click` |
| 2 | **`bold-contrarian`** | 3-word contrarian thesis slams full-width (`"STOP USING CHROME."`) | Red strike-through or color inversion flips into proof | `sfx:impact` |
| 3 | **`stat-shock`** | Giant `200px` metric ticks rapidly (`0 -> 466 KB`) | Comparative rival bar (`420 MB`) towers awkwardly beside it | `sfx:riser` + `sfx:pop` |
| 4 | **`broken-demo`** | Progress bar frozen at `99%` with red fan-heat meter rising | Panel cracks/slams away revealing clean instant green `100%` | `sfx:glitch` + `sfx:impact` |
| 5 | **`curiosity-gap`** | Blurred/silhouetted mystery result + `"How did 1 file render all this?"` | Fast 0.4s flash teaser of final climax frame, then rewind | `sfx:whoosh` |
| 6 | **`visual-metaphor`** | Physical metaphor moving on frame 0 (heavy anchor vs feather) | Label stamps onto each object connecting metaphor to topic | `sfx:swoosh` |
| 7 | **`countdown-timer`** | Bold `00:03.00` ticking digital clock counting down fast | Hits `00:00.00` right as the core revelation drops | `sfx:click` × 3 + `sfx:impact` |
| 8 | **`text-behind-subject`** | Huge `240px` keyword slides up behind foreground speaker/object | Subject shifts left as 3-item checklist pops on right | `sfx:swoosh` + `sfx:pop` |
| 9 | **`before-after-wipe`** | Vertical/horizontal glowing divider bar sweeps across split screen | Pauses 0.7s on crisp "After" side before diving into how | `sfx:whoosh` + `sfx:chime` |
| 10 | **`pov-notification`** | Lockscreen clock (`09:41`) + `"POV: Your render just finished 5× faster"` | Notification expands seamlessly into full-screen app frame | `sfx:pop` + `sfx:swoosh` |

## Retention Audit Rule
Take a snapshot at **`--at 0.4,1.8,3.2`** (`arcamotion snapshot index.html --at 0.4,1.8,3.2 -o hook_qa`):
- At **`0.4 s`**: Is the hook already unmistakable, crisp, and legible at phone thumbnail size?
- At **`1.8 s`**: Has an escalation or second micro-beat happened (not a dead static frame)?
- At **`3.2 s`**: Has the composition cleanly transitioned into the core narrative?
