#!/usr/bin/env python3
"""Synthesize a crisp, musical, broadcast-grade 48kHz stereo SFX + ambient track
synchronized to the 14.0s ArcaMotion Benchmark Showcase timeline."""
import math
import random
import struct
import wave
import os

SR = 48000
DUR = 14.0
N = int(SR * DUR)

buf_l = [0.0] * N
buf_r = [0.0] * N


def add_sample(idx, vl, vr):
    if 0 <= idx < N:
        buf_l[idx] += vl
        buf_r[idx] += vr


def add_ambient_bed():
    """Warm, deep futuristic synth pad (C2 + G2 + D3 + subtle 120 BPM pulse)."""
    freqs = [(65.41, 0.14), (98.00, 0.10), (146.83, 0.065), (196.00, 0.038)]
    two_pi = 2.0 * math.pi
    for i in range(N):
        t = i / SR
        # Smooth fade in (0..0.8s) and fade out (12.6..14.0s)
        env = min(1.0, t / 0.8) * min(1.0, max(0.0, (DUR - t) / 1.4))
        # Subtle breathing 120 BPM sidechain pulse
        beat = 0.78 + 0.22 * (0.5 - 0.5 * math.cos(two_pi * 2.0 * t))
        vl = 0.0
        vr = 0.0
        for idx, (f, g) in enumerate(freqs):
            detune = 0.18 * (idx + 1)
            vl += math.sin(two_pi * (f - detune) * t) * g
            vr += math.sin(two_pi * (f + detune) * t) * g
        # Soft harmonic shimmer around 392Hz
        shimmer = math.sin(two_pi * 392.0 * t) * 0.015 * (0.5 + 0.5 * math.sin(two_pi * 0.35 * t))
        buf_l[i] += (vl + shimmer) * env * beat
        buf_r[i] += (vr - shimmer * 0.8) * env * beat


def add_sub_boom(t0, f_start=115.0, f_end=36.0, dur=0.95, gain=0.62):
    """Cinematic pitch-dropping sub-bass impact."""
    i0 = int(t0 * SR)
    n = int(dur * SR)
    phase = 0.0
    two_pi = 2.0 * math.pi
    for k in range(n):
        u = k / n
        f = f_end + (f_start - f_end) * math.exp(-u * 7.5)
        phase += two_pi * f / SR
        env = min(1.0, k / (0.006 * SR)) * math.exp(-u * 4.2)
        s = math.sin(phase) * gain * env
        # Subtle warm 2nd harmonic punch at attack
        s += math.sin(phase * 2.0) * gain * 0.18 * math.exp(-u * 16.0)
        add_sample(i0 + k, s, s)


def add_whoosh(t0, dur=0.52, pan_start=-0.75, pan_end=0.75, gain=0.28, bright=0.35):
    """Smooth stereo filtered-noise air whoosh (2-pole resonant lowpass sweep)."""
    rng = random.Random(int(t0 * 1000) + 17)
    i0 = int(t0 * SR)
    n = int(dur * SR)
    lp1 = 0.0
    lp2 = 0.0
    for k in range(n):
        u = k / n
        # Bell-shaped envelope
        env = math.sin(math.pi * u) ** 1.6
        # Sweep cutoff up then down
        cut = 0.025 + bright * (math.sin(math.pi * u) ** 2.0)
        noise = rng.uniform(-1.0, 1.0)
        lp1 += cut * (noise - lp1)
        lp2 += cut * (lp1 - lp2)
        # Band-ish subtraction removes muddy DC
        sig = (lp1 - lp2 * 0.55) * env * gain * 2.4
        pan = pan_start + (pan_end - pan_start) * u
        gl = math.sqrt(0.5 * (1.0 - pan))
        gr = math.sqrt(0.5 * (1.0 + pan))
        add_sample(i0 + k, sig * gl, sig * gr)


def add_pluck(t0, freq, dur=0.34, gain=0.26, pan=0.0):
    """Crisp glassy FM marimba/bell UI hit."""
    i0 = int(t0 * SR)
    n = int(dur * SR)
    two_pi = 2.0 * math.pi
    gl = math.sqrt(0.5 * (1.0 - pan))
    gr = math.sqrt(0.5 * (1.0 + pan))
    for k in range(n):
        t = k / SR
        u = k / n
        env = min(1.0, t / 0.003) * math.exp(-u * 7.2)
        mod = math.sin(two_pi * freq * 2.0 * t) * 1.4 * math.exp(-u * 14.0)
        sig = (math.sin(two_pi * freq * t + mod) + 0.25 * math.sin(two_pi * freq * 3.0 * t) * math.exp(-u * 12.0)) * env * gain
        add_sample(i0 + k, sig * gl, sig * gr)


def add_tick(t0, freq=1850.0, gain=0.14, pan=0.0):
    """Ultra-crisp micro UI click/tick."""
    i0 = int(t0 * SR)
    n = int(0.032 * SR)
    two_pi = 2.0 * math.pi
    gl = math.sqrt(0.5 * (1.0 - pan))
    gr = math.sqrt(0.5 * (1.0 + pan))
    for k in range(n):
        t = k / SR
        env = math.exp(-t * 140.0)
        sig = math.sin(two_pi * freq * t) * env * gain
        add_sample(i0 + k, sig * gl, sig * gr)


def add_chord(t0, freqs, dur=1.6, gain=0.22):
    """Lush stereo major-7th / major-9th resolving synth chord."""
    i0 = int(t0 * SR)
    n = int(dur * SR)
    two_pi = 2.0 * math.pi
    nf = len(freqs)
    for k in range(n):
        t = k / SR
        u = k / n
        env = min(1.0, t / 0.025) * math.exp(-u * 3.1)
        vl = 0.0
        vr = 0.0
        for idx, f in enumerate(freqs):
            pan = -0.55 + 1.1 * (idx / max(1, nf - 1))
            s = (math.sin(two_pi * f * t) + 0.18 * math.sin(two_pi * f * 2.0 * t) * math.exp(-u * 6.0))
            vl += s * math.sqrt(0.5 * (1.0 - pan))
            vr += s * math.sqrt(0.5 * (1.0 + pan))
        scale = gain * env / math.sqrt(nf)
        add_sample(i0 + k, vl * scale, vr * scale)


# 1. Ambient rhythmic bed
add_ambient_bed()

# 2. Scene 1 (0.0s - 2.6s): Hero Intro
add_sub_boom(0.05, 110.0, 36.0, 1.05, 0.58)
add_whoosh(0.18, 0.55, -0.8, 0.8, 0.25, 0.38)
add_pluck(0.45, 523.25, 0.45, 0.22, -0.25)   # C5
add_pluck(0.62, 659.25, 0.45, 0.22, 0.25)    # E5
add_pluck(0.80, 783.99, 0.55, 0.24, 0.0)     # G5
add_tick(1.15, 2200.0, 0.12, 0.0)

# 3. Scene 2 (2.6s - 6.2s): CPU Showdown (libx264)
add_whoosh(2.55, 0.46, 0.8, -0.8, 0.28, 0.42)
add_sub_boom(2.68, 95.0, 42.0, 0.55, 0.36)
# 4 race bars locking in
add_pluck(3.05, 523.25, 0.32, 0.22, -0.45)   # ArcaMotion bar
add_pluck(3.35, 587.33, 0.32, 0.20, -0.15)   # BloodMotion bar
add_pluck(3.65, 659.25, 0.32, 0.20, 0.15)    # fframes bar
add_pluck(3.95, 783.99, 0.32, 0.20, 0.45)    # HyperFrames bar
# Subtle counter ticks
for tk in [3.20, 3.50, 3.80, 4.10, 4.30]:
    add_tick(tk, 1950.0, 0.08, 0.2)
# Champion badge lock!
add_sub_boom(4.50, 100.0, 38.0, 0.65, 0.42)
add_chord(4.50, [261.63, 329.63, 392.00, 493.88, 587.33], 1.25, 0.24)  # Cmaj9

# 4. Scene 3 (6.2s - 9.6s): HW Showdown (VideoToolbox)
add_whoosh(6.15, 0.46, -0.8, 0.8, 0.28, 0.44)
add_sub_boom(6.28, 105.0, 40.0, 0.55, 0.38)
# 4 HW bars locking in
add_pluck(6.62, 587.33, 0.32, 0.24, -0.45)   # ArcaMotion HW (36.08s)
add_pluck(6.92, 659.25, 0.32, 0.20, -0.15)   # HyperFrames HW
add_pluck(7.22, 783.99, 0.32, 0.20, 0.15)    # fframes HW
add_pluck(7.52, 440.00, 0.28, 0.16, 0.45)    # BloodMotion N/A muted low hit
for tk in [6.78, 7.08, 7.38, 7.68]:
    add_tick(tk, 2100.0, 0.08, -0.2)
# Champion 36.08s lock!
add_sub_boom(7.95, 112.0, 36.0, 0.72, 0.46)
add_chord(7.95, [293.66, 369.99, 440.00, 554.37, 659.25], 1.30, 0.25)  # Dmaj9

# 5. Scene 4 (9.6s - 12.2s): Efficiency Bento KPIs
add_whoosh(9.55, 0.44, 0.75, -0.75, 0.26, 0.40)
add_pluck(9.72, 392.00, 0.42, 0.26, -0.55)   # 85.0 MB RAM
add_pluck(10.02, 493.88, 0.42, 0.26, 0.0)    # 270 KB Binary
add_pluck(10.32, 587.33, 0.48, 0.28, 0.55)   # 5.8 MB MP4
add_tick(10.75, 2400.0, 0.10, 0.0)

# 6. Scene 5 (12.2s - 14.0s): Outro Lockup
add_whoosh(12.15, 0.50, -0.7, 0.7, 0.24, 0.34)
add_sub_boom(12.25, 92.0, 34.0, 1.15, 0.48)
add_chord(12.25, [261.63, 329.63, 392.00, 493.88, 587.33, 783.99], 1.70, 0.28)

# Master soft limiter & normalize to -1.5 dBFS
peak = max(max(abs(x) for x in buf_l), max(abs(x) for x in buf_r), 1e-6)
target = 0.84
gain_norm = target / peak

out_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "sfx_mix.wav")
with wave.open(out_path, "wb") as wf:
    wf.setnchannels(2)
    wf.setsampwidth(2)
    wf.setframerate(SR)
    frames = bytearray(N * 4)
    for i in range(N):
        sl = math.tanh(buf_l[i] * gain_norm * 1.12) * 32760.0
        sr = math.tanh(buf_r[i] * gain_norm * 1.12) * 32760.0
        struct.pack_into("<hh", frames, i * 4, int(max(-32767, min(32767, sl))), int(max(-32767, min(32767, sr))))
    wf.writeframes(frames)

print(f"Wrote {out_path} ({DUR:.1f}s, {SR}Hz stereo, {os.path.getsize(out_path)/1024:.1f} KB)")
