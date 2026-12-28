#!/usr/bin/env bash
# Reproducible Head-to-Head Benchmark: ArcaMotion vs BloodMotion vs HyperFrames
# Runs 3 cold rounds on an identical composition (default: examples/motion-cards/index.html),
# reports cold startup, median wall time, effective FPS, peak RSS, MP4 size, and SSIM/PSNR.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SCENE="${1:-$ROOT/examples/motion-cards/index.html}"
AM="${ARCAMOTION_BIN:-$ROOT/build/arcamotion}"
BM="${BLOODMOTION_BIN:-$(command -v bloodmotion || true)}"
HF="${HYPERFRAMES_BIN:-$(command -v hyperframes || true)}"

TMP="$(mktemp -d "${TMPDIR:-/tmp}/arca_h2h.XXXXXX")"
trap 'rm -rf "$TMP"' EXIT

echo "================================================================"
echo "  ArcaMotion Reproducible Head-to-Head Benchmark (CR-22)"
echo "================================================================"
echo "Scene: $SCENE"
echo "OS:    $(uname -s) $(uname -m)"
echo "AM:    $($AM --version)"
[ -n "$BM" ] && echo "BM:    $($BM --version)" || echo "BM:    (not installed — skipped)"
[ -n "$HF" ] && echo "HF:    $($HF --version)" || echo "HF:    (not installed — set HYPERFRAMES_BIN to include)"
echo ""

python3 - "$AM" "$BM" "$HF" "$SCENE" "$TMP" <<'PY'
import sys, os, re, time, statistics, subprocess

AM, BM, HF, SCENE, TMP = sys.argv[1:6]
SCENE_DIR = os.path.dirname(os.path.abspath(SCENE))

def get_frames(mp4):
    p = subprocess.run(["ffprobe", "-v", "error", "-select_streams", "v:0",
                        "-show_entries", "stream=nb_frames", "-of", "csv=p=0", mp4],
                       capture_output=True, text=True)
    try: return int(p.stdout.strip())
    except: return 0

def cold_startup_ms(bin_path):
    vals = []
    for _ in range(5):
        t0 = time.monotonic()
        subprocess.run([bin_path, "--version"], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        vals.append((time.monotonic() - t0) * 1000.0)
    return statistics.median(vals)

def measure_rss_cmd(cmd, tlog):
    if sys.platform == "darwin":
        return ["/usr/bin/time", "-l"] + cmd, r"(\d+)\s+maximum resident set size", 1024 * 1024
    return ["/usr/bin/time", "-v"] + cmd, r"Maximum resident set size \(kbytes\):\s*(\d+)", 1024

def bench_3x(label, cmd_fn):
    times, rsses, sizes = [], [], []
    last_mp4, frames = None, 0
    for r in range(3):
        out_mp4 = os.path.join(TMP, f"{label}_{r}.mp4")
        tlog = os.path.join(TMP, f"{label}_{r}.time")
        full_cmd, rx, div = measure_rss_cmd(cmd_fn(out_mp4), tlog)
        t0 = time.monotonic()
        with open(tlog, "w") as tf:
            p = subprocess.run(full_cmd, stdout=subprocess.DEVNULL, stderr=tf)
        dt = time.monotonic() - t0
        if p.returncode != 0:
            print(f"{label} run {r+1} FAILED (rc={p.returncode})")
            return None
        txt = open(tlog).read()
        m = re.search(rx, txt)
        rss_mb = int(m.group(1)) / div if m else 0.0
        times.append(dt); rsses.append(rss_mb); sizes.append(os.path.getsize(out_mp4))
        last_mp4 = out_mp4
        frames = get_frames(out_mp4)
    med_t = statistics.median(times)
    fps = frames / med_t if med_t > 0 else 0
    print(f"{label:12s} | 3x={[round(x,3) for x in times]} | median={med_t:.3f}s ({fps:.1f} fps) | RSS={statistics.median(rsses):.1f} MB | size={statistics.median(sizes)/1024:.1f} KB")
    return last_mp4

print(f"Cold startup (--version, 5x median): ArcaMotion={cold_startup_ms(AM):.1f} ms"
      + (f", BloodMotion={cold_startup_ms(BM):.1f} ms" if BM else "")
      + (f", HyperFrames={cold_startup_ms(HF):.1f} ms" if HF else ""))
print("")

am_mp4 = bench_3x("ArcaMotion", lambda o: [AM, "render", SCENE, "-q", "standard", "--no-cache", "--quiet", "-o", o])
bm_mp4 = bench_3x("BloodMotion", lambda o: [BM, "render", SCENE, "-q", "standard", "--no-cache", "--quiet", "-o", o]) if BM else None
hf_mp4 = bench_3x("HyperFrames", lambda o: [HF, "render", SCENE_DIR, "-q", "standard", "--quiet", "-o", o]) if HF else None

def ssim_vs(a, b, tag):
    if not a or not b: return
    p = subprocess.run(["ffmpeg", "-i", a, "-i", b, "-lavfi", "ssim;[0:v][1:v]psnr", "-f", "null", "-"],
                       capture_output=True, text=True)
    lines = [l for l in p.stderr.splitlines() if "SSIM" in l or "PSNR" in l]
    print(f"\nVisual Parity ({tag}):")
    for l in lines[-2:]:
        print(" ", l)

ssim_vs(am_mp4, bm_mp4, "ArcaMotion vs BloodMotion")
ssim_vs(am_mp4, hf_mp4, "ArcaMotion vs HyperFrames")
PY
