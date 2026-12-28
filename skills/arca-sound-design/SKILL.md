---
name: arca-sound-design
description: Add beat-locked sound effects, procedural SFX + DSP chains, loudness-measured audio mixes (-16 LUFS, true peak < -4 dBFS), and verified audio cues to ArcaMotion videos. Consolidated from sound-effects (Vox sound-pass method), video-shotcraft sound design, and ArcaMotion's native procedural SFX engine.
---

# ArcaMotion — Sound Design, Procedural SFX & Measured Mixing

AI agents cannot hear — so sound design must be **cue-driven, beat-aligned, license-verified, and numerically measured** on the final exported MP4.

## 1. Native Procedural SFX & DSP Chain (Zero External Assets Needed)

ArcaMotion synthesizes 12 motion-graphics SFX presets at **48 kHz stereo 16-bit PCM** directly inside the engine, with an optional WebAudio-grade DSP chain (`lowpass`, `highpass`, `saturate`, `bitcrush`, `delay`, `reverb`, `compress`, true-peak soft limiter):

| Cue Type | Inline HTML Tag | Timing Rule |
| --- | --- | --- |
| Transition / slide | `<audio src="sfx:whoosh" data-start="1.93" data-duration="0.6" data-volume="0.7" data-fx="reverb=0.25">` | Start **2 frames early** so the peak hits the cut. |
| Fast UI whip | `<audio src="sfx:swoosh" data-start="3.0" data-duration="0.35" data-volume="0.65">` | Match move duration closely. |
| Card / badge appear | `<audio src="sfx:pop" data-start="2.4" data-duration="0.25" data-volume="0.6">` | Land **on the frame**. |
| Toggle / button press | `<audio src="sfx:click" data-start="4.1" data-duration="0.15" data-volume="0.55">` | Land on contact frame. |
| Build-up into reveal | `<audio src="sfx:riser" data-start="5.0" data-duration="1.5" data-volume="0.65">` | **End** exactly on the reveal hit. |
| Hero reveal / slam | `<audio src="sfx:impact" data-start="6.5" data-duration="1.1" data-volume="0.85" data-fx="compress">` | Loudest SFX in the mix. |
| Bass drop / outro hit | `<audio src="sfx:subdrop" data-start="12.0" data-duration="1.4" data-volume="0.8">` | Low-end weight on climax. |
| Success / brand lockup | `<audio src="sfx:chime" data-start="13.5" data-duration="1.3" data-volume="0.7" data-fx="reverb=0.35">` | Gentle shimmer/ring-out (`shimmer` alt). |
| Tech / error accent | `<audio src="sfx:glitch" data-start="8.2" data-duration="0.3" data-volume="0.55" data-fx="bitcrush=6">` | Short percussive digital accent. |
| Terminal typing | `<audio src="sfx:typewriter" data-start="3.2" data-duration="0.1" data-volume="0.4">` | Low volume, spaced per keypress. |
| Ambient bed | `<audio src="sfx:pad" data-start="0.0" data-duration="15.0" data-volume="0.35" data-fade-in="0.8" data-fade-out="1.2">` | Subtle harmonic foundation. |

Generate standalone WAV files via CLI anytime:
```sh
arcamotion sfx list
arcamotion sfx gen whoosh -d 0.7 -o assets/whoosh.wav
```

## 2. Recorded CC0 / User Audio & License Discipline
- When using external recorded SFX or music, verify license terms (CC0 / user-owned / cleared commercial license) and record source credits in `CREDITS.txt`.
- Use `<audio src="music.wav" data-start="0" data-trim-start="4.0" data-fade-in="0.5" data-fade-out="1.5" data-volume="0.35">` for clean trimming and fades.
- **Mix hierarchy**: `Voiceover > SFX > Music bed` (keep music ~`-12 dB` under SFX, duck `8–12 dB` under voiceover).

## 3. Measure the Exported MP4 (Never Guess)
Always measure the **final exported MP4** with FFmpeg EBU R128 loudness & true-peak metering (target **~`-16 LUFS` integrated**, **true peak `< -4 dBFS`** so AAC compression never clips):

```sh
ffmpeg -nostats -i out.mp4 -af ebur128=peak=true -f null - 2>&1 | tail -12
ffmpeg -nostats -i out.mp4 -ac 1 -af ebur128=peak=true -f null - 2>&1 | tail -12   # mono compatibility check
```

Hand the user the **5 highest-risk timestamps** (biggest reveal hit, riser→impact handoff, fastest cut, typing section, end fade) for final headphone verification.

## Deep References

- [references/sound-pass-playbook.md](references/sound-pass-playbook.md) — The 4-layer loudness hierarchy, frame-accurate beat-spotting rules, FFmpeg EBU R128 verification, and multi-track HTML mix patterns.
- [references/procedural-sfx-dsp.md](references/procedural-sfx-dsp.md) — Full table of all 12 built-in 48 kHz stereo SFX presets, inline `data-fx` DSP chain tokens, and `arcamotion sfx` CLI usage.
