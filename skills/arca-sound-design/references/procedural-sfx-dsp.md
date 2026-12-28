# Procedural SFX Presets & Native DSP Chain Reference

ArcaMotion embeds a native 48 kHz stereo 16-bit procedural synthesizer and DSP processor (`pkg/raster/csrc/arca_sound_fx.c`). Use presets directly in HTML via `src="sfx:<preset>"` or export standalone `.wav` files via CLI.

## 1. All 12 Built-In Procedural SFX Presets

| Preset (`sfx:<name>`) | Acoustic Profile | Ideal Duration | Best Motion Pairing |
|-----------------------|------------------|----------------|---------------------|
| `whoosh` | Swept resonant bandpass air rush | `0.45 – 0.90 s` | Camera pans, full-scene wipes, 3D card fly-ins |
| `swoosh` | Fast, crisp high-frequency whip | `0.20 – 0.40 s` | Lower-third mask reveal, fast UI drawer slide |
| `pop` | Snappy pitch-envelope bubble/card pop | `0.15 – 0.30 s` | Staggered bento cards, badges, chart bars, notifications |
| `click` | Crisp mechanical tactile switch click | `0.08 – 0.18 s` | Cursor clicks, toggle switches, timeline ticks |
| `impact` | Heavy cinematic transient hit + sub thump | `0.50 – 1.20 s` | Hero title slam, thesis reveal, hard beat cut |
| `subdrop` | Deep downward 808/sine sub-bass plunge | `0.80 – 1.80 s` | Major act pivot, finale lockup, dramatic slowdown |
| `chime` | Warm harmonic major-chord bell decay | `1.00 – 2.20 s` | Success state, metric milestone, clean logo resolve |
| `shimmer` | Sparkling staggered high-harmonic tail | `1.00 – 2.50 s` | Specular glint sweep, magic/AI reveal, light flare |
| `riser` | Rising pitch & filter sweep tension builder | `0.80 – 3.00 s` | Leading directly into an `impact` or `subdrop` |
| `pad` | Lush sustained stereo ambient chord bed | `4.00 – 30.0 s` | Quiet background atmosphere under explainers/demos |
| `glitch` | Digital bit-gated noise burst | `0.12 – 0.35 s` | RGB chromatic tear, terminal error, cyber cut |
| `typewriter` | Crisp mechanical keystroke tick | `0.06 – 0.12 s` | Terminal typing, code demo, Ink Press counters |

---

## 2. Inline DSP Chain (`data-fx="..."`)

Apply real-time DSP shaping to **any** `<audio>` track (both procedural `sfx:*` and external `.wav`/`.mp3` files) using semicolon-separated tokens (plus HTML attributes `data-fade-in`, `data-fade-out`, `data-trim-start`, `data-trim-end`, `data-loop`):

| Token / Parameter | Range / Units | Effect |
|-------------------|---------------|--------|
| `lowpass=<Hz>` | `200` – `18000` (Hz) | Warmth / muffled underwater or background bed (`lowpass=1800`) |
| `highpass=<Hz>` | `40` – `4000` (Hz) | Remove sub mud from clicks, whooshes, or crowded mixes (`highpass=120`) |
| `reverb=<mix>` | `0.0` – `1.0` | Stereo room/hall tail (`0.25` = studio room, `0.65` = cinematic hall) |
| `delay=<sec>` | `0.05` – `1.0` (s) | Stereo echo/slapback delay for futuristic chimes or glitches (`delay=0.18`) |
| `saturate=<drive>` | `1.0` – `6.0` | Warm analog tanh harmonic drive (`saturate=2.0`) |
| `bitcrush=<bits>` | `2` – `12` | Lo-fi digital bit reduction (`bitcrush=6`) for retro/glitch hits |
| `compress` | flag | Broadcast RMS dynamic compression for punchy impacts |
| `limit` | flag | True-peak soft limiter preventing digital clipping |

Example:
```html
<audio src="sfx:whoosh" data-start="2.35" data-duration="0.6" data-volume="0.45"
       data-fade-in="0.05" data-fade-out="0.12"
       data-fx="lowpass=4200;highpass=120;reverb=0.3;compress;limit"></audio>
```

---

## 3. Standalone CLI Generator (`arcamotion sfx`)

Generate reusable 48 kHz stereo WAV files directly from the CLI for inspection, external editing, or custom compositions:
```sh
arcamotion sfx list
arcamotion sfx gen whoosh -d 0.7 -o assets/whoosh.wav
arcamotion sfx gen subdrop -d 1.4 -o assets/subdrop.wav
arcamotion sfx gen chime -d 1.8 -o assets/chime.wav
```
