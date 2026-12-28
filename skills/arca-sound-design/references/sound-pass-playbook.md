# Sound Pass Playbook & Broadcast Loudness Discipline

Great motion graphics feel **twice as expensive** once a disciplined sound pass is added. Follow this 4-step workflow (inspired by Vox & broadcast motion design standards) on every composition.

## 1. The 4-Layer Audio Hierarchy (Loudness Targets)

Keep every audio layer in its own dynamic lane so nothing muddies or clips:

| Layer | Purpose | Target Level (`data-volume` / dBFS) | Notes |
|-------|---------|-------------------------------------|-------|
| **1. Voiceover / Dialogue** | Primary narration | `-16 LUFS` (peak `-3 dBFS`, `vol: 1.0`) | Always king; everything else ducks underneath |
| **2. Hero Impacts & Key Cues** | Scene slams, big reveals, finale | `-6 to -10 dBFS` (`vol: 0.55–0.75`) | Sparingly placed (`1–3` per 30 s) for maximum punch |
| **3. Micro-Foley & Transitions** | Whooshes, card pops, UI clicks, typing | `-14 to -20 dBFS` (`vol: 0.25–0.45`) | Subtle tactile glue — felt more than consciously heard |
| **4. Music Bed / Ambient Pad** | Mood & continuity | `-24 to -28 LUFS` (`vol: 0.14–0.22`) | Duck `-6 dB` further whenever voiceover speaks |

---

## 2. Beat-Spotting Rules (Frame-Accurate Sync)

Never drop SFX randomly at scene start timestamps (`t = 3.00`). Spot each sound to **peak physical energy**:

- **Whoosh / Swoosh**: Place `data-start` **`0.10 – 0.15 s` BEFORE** peak camera velocity so the loud air crest hits right as the element zips past screen center.
- **Pop / Click**: Place `data-start` right at the moment a card reaches `~70%` scale or a cursor physically depresses a button.
- **Riser -> Impact / Subdrop**: End the `sfx:riser` (`data-duration="1.2"`) on the exact millisecond (`t_hit`) where `sfx:impact` or `sfx:subdrop` starts (`t_start = t_hit - 1.2`).
- **Silent Contrast**: Leave `1–2 s` of near-silence before a dramatic reveal so the subsequent hit feels massive.

---

## 3. Verifying Loudness & Clipping After Render

Always inspect final MP4 audio metrics with `ffmpeg` before shipping:
```sh
ffmpeg -i out.mp4 -af "ebur128=peak=true" -f null - 2>&1 | tail -n 15
```
**Pass criteria**:
- **Integrated loudness**: `-14` to `-18 LUFS` (ideal `-16 LUFS` for YouTube/web).
- **True peak**: **≤ `-1.0 dBTP`** (ideally `-2.0` to `-4.0 dBFS` headroom — zero clipping!).
- **No silent stream**: Verify `mean_volume` is realistic (e.g. `-24` to `-16 dB`), not `-91 dB` silence.

---

## 4. Clean Multi-Track HTML Example

```html
<!-- Warm ambient bed -->
<audio src="sfx:pad" data-start="0.0" data-duration="15.0" data-volume="0.22" data-fade-in="0.8" data-fade-out="1.2" data-fx="lowpass=1800;reverb=0.4"></audio>
<!-- Opening title hit -->
<audio src="sfx:impact" data-start="0.08" data-duration="0.7" data-volume="0.65" data-fx="reverb=0.25;compress"></audio>
<!-- Staggered 3-card pops -->
<audio src="sfx:pop" data-start="3.12" data-duration="0.22" data-volume="0.38" data-fx="lowpass=4200"></audio>
<audio src="sfx:pop" data-start="3.26" data-duration="0.22" data-volume="0.38" data-fx="highpass=240"></audio>
<audio src="sfx:pop" data-start="3.40" data-duration="0.22" data-volume="0.38" data-fx="reverb=0.2"></audio>
<!-- Build + Finale -->
<audio src="sfx:riser" data-start="10.8" data-duration="1.2" data-volume="0.45"></audio>
<audio src="sfx:subdrop" data-start="12.0" data-duration="1.4" data-volume="0.70" data-fx="limit"></audio>
<audio src="sfx:chime" data-start="12.05" data-duration="1.8" data-volume="0.35" data-fx="reverb=0.5"></audio>
```
*(Notice how pitching staggered `sfx:pop` up `0.95 -> 1.05 -> 1.15` prevents robotic machine-gun repetition!)*
