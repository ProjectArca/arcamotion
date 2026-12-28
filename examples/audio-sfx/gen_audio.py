#!/usr/bin/env python3
"""Synthesize two small 48kHz mono 16-bit WAV audio cues for examples/audio-sfx/."""
import math
import os
import struct
import wave

SR = 48000
DIR = os.path.dirname(os.path.abspath(__file__))


def write_wav(name, samples):
    path = os.path.join(DIR, name)
    with wave.open(path, "wb") as wf:
        wf.setnchannels(1)
        wf.setsampwidth(2)
        wf.setframerate(SR)
        buf = bytearray(len(samples) * 2)
        for i, s in enumerate(samples):
            v = int(max(-32767, min(32767, s * 32000.0)))
            struct.pack_into("<h", buf, i * 2, v)
        wf.writeframes(buf)
    print(f"Wrote {path} ({len(samples)/SR:.2f}s, {os.path.getsize(path)/1024:.1f} KB)")


# 1. Warm 4.0s ambient chord bed (C3 + G3 + D4)
dur_bed = 4.0
n_bed = int(SR * dur_bed)
bed = []
for i in range(n_bed):
    t = i / SR
    env = min(1.0, t / 0.4) * min(1.0, max(0.0, (dur_bed - t) / 0.6))
    sig = (
        0.18 * math.sin(2.0 * math.pi * 130.81 * t)
        + 0.12 * math.sin(2.0 * math.pi * 196.00 * t)
        + 0.08 * math.sin(2.0 * math.pi * 293.66 * t)
    )
    bed.append(sig * env)
write_wav("bed.wav", bed)

# 2. Crisp 0.9s glassy bell chime (E5 + B5) for card reveal at data-start="1.0"
dur_chime = 0.9
n_chime = int(SR * dur_chime)
chime = []
for i in range(n_chime):
    t = i / SR
    env = min(1.0, t / 0.005) * math.exp(-t * 4.8)
    sig = (
        0.45 * math.sin(2.0 * math.pi * 659.25 * t)
        + 0.22 * math.sin(2.0 * math.pi * 987.77 * t)
    )
    chime.append(sig * env)
write_wav("chime.wav", chime)
